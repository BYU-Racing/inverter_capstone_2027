/*
 * Resolver excitation PWM test -- NUCLEO-G474RE (STM32G474RE)
 *
 * Generates a sine-modulated PWM for the resolver AFE excitation input
 * (EXC_PWM_IN -> R7/C14 -> C1/R1 -> U1A/U1B bridge driver).
 *
 *   PWM out : PA8  (Arduino D7), TIM1_CH1, 680 kHz, 3.3 V
 *   Sine    : 10 kHz, 68 PWM periods per cycle, fed to TIM1->CCR1 by DMA
 *             (no CPU load, exact 10.000 kHz relative to the timer clock)
 *   Sync    : PA10 (Arduino D2), 10 kHz square, rising edge near the
 *             sine's upward zero crossing -> use as scope trigger
 *   LED     : PA5 (LD2) heartbeat
 *   Serial  : ST-LINK virtual COM port (LPUART1, PA2/PA3), 115200 8N1
 *
 * Serial commands (amplitude = PWM modulation depth m):
 *   0..9   set depth to 0%..90%      +  / -   step depth by 5%
 *   m      set depth to 95%           ?        print status
 *   Depth d means duty swings (50 - d/2)% .. (50 + d/2)%.
 *
 * Starts at 30% depth (about what the board sees today). Raise it in steps
 * with the resolver connected and stop if the op-amp outputs flatten.
 *
 * Clock: HSI16 -> PLL -> 170 MHz (no HSE needed). HSI is +/-1 %, fine for test.
 */
#include "stm32g4xx_hal.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* ---------------- configuration ---------------- */
#define TIM_CLK_HZ          170000000u
#define PWM_FREQ_HZ         680000u
#define EXC_FREQ_HZ         10000u
#define PWM_COUNTS          (TIM_CLK_HZ / PWM_FREQ_HZ)     /* 250 */
#define PWM_ARR             (PWM_COUNTS - 1u)              /* 249 */
#define SAMPLES_PER_CYCLE   (PWM_FREQ_HZ / EXC_FREQ_HZ)    /* 68  */

#define DEPTH_START_PCT     30
#define DEPTH_MAX_PCT       98

/* Expected 10 kHz levels at 100 % depth (simulated, R7=4.7k C14=1n R1=5.1k
 * R2=30k C1=15n, resolver 16 ohm + 1.9 mH). Scale linearly with depth. */
#define EXP_NODE_MVPP_FULL      1700    /* top of C14 (R7 node)            */
#define EXP_OPAMP_MVPP_FULL     9800    /* each op-amp output to GND       */
#define EXP_WINDING_MVPP_FULL  19600    /* across the excitation winding   */

#if (TIM_CLK_HZ % PWM_FREQ_HZ) != 0 || (PWM_FREQ_HZ % EXC_FREQ_HZ) != 0
#error "PWM and excitation frequencies must divide the timer clock evenly"
#endif

#define SYNC_PORT   GPIOA
#define SYNC_PIN    GPIO_PIN_10
#define LED_PORT    GPIOA
#define LED_PIN     GPIO_PIN_5

/* ---------------- globals ---------------- */
static TIM_HandleTypeDef  htim1;
static DMA_HandleTypeDef  hdma_tim1_ch1;
static UART_HandleTypeDef hlpuart1;

static uint32_t sine_table[SAMPLES_PER_CYCLE];
static int depth_pct = DEPTH_START_PCT;

/* ---------------- prototypes ---------------- */
static void SystemClock_Config(void);
static void GPIO_Init(void);
static void LPUART1_Init(void);
static void TIM1_Init(void);
static void build_table(int pct);
static void print_status(void);
static void uart_puts(const char *s);
void Error_Handler(void);

/* ======================================================================= */
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    GPIO_Init();
    LPUART1_Init();

    build_table(depth_pct);
    TIM1_Init();

    if (HAL_TIM_PWM_Start_DMA(&htim1, TIM_CHANNEL_1, sine_table,
                              SAMPLES_PER_CYCLE) != HAL_OK)
        Error_Handler();

    uart_puts("\r\n=== Resolver excitation PWM test (NUCLEO-G474RE) ===\r\n");
    uart_puts("PWM on PA8 (D7) 680 kHz, 10 kHz sine; sync on PA10 (D2)\r\n");
    uart_puts("Keys: 0-9 = 0-90% depth, m = 95%, +/- = 5% steps, ? = status\r\n");
    print_status();

    uint32_t last_blink = HAL_GetTick();
    for (;;)
    {
        uint8_t c;
        if (HAL_UART_Receive(&hlpuart1, &c, 1, 10) == HAL_OK)
        {
            int new_pct = depth_pct;
            if (c >= '0' && c <= '9')           new_pct = (c - '0') * 10;
            else if (c == 'm' || c == 'M')      new_pct = 95;
            else if (c == '+' || c == '=')      new_pct += 5;
            else if (c == '-' || c == '_')      new_pct -= 5;
            else if (c == '?')                  { print_status(); continue; }
            else                                continue;

            if (new_pct < 0)              new_pct = 0;
            if (new_pct > DEPTH_MAX_PCT)  new_pct = DEPTH_MAX_PCT;
            depth_pct = new_pct;
            build_table(depth_pct);     /* DMA picks it up within one cycle */
            print_status();
        }

        if (HAL_GetTick() - last_blink >= 250u)
        {
            last_blink = HAL_GetTick();
            HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        }
    }
}

/* ---------------- sine table ----------------
 * duty = CCR / PWM_COUNTS = 0.5 * (1 + m * sin(theta))                   */
static void build_table(int pct)
{
    const float half = PWM_COUNTS / 2.0f;
    const float m = pct / 100.0f;
    for (uint32_t i = 0; i < SAMPLES_PER_CYCLE; i++)
    {
        float s = sinf(2.0f * (float)M_PI * (float)i / (float)SAMPLES_PER_CYCLE);
        int v = (int)(half * (1.0f + m * s) + 0.5f);
        if (v < 0) v = 0;
        if (v > (int)PWM_ARR) v = (int)PWM_ARR;   /* keep CC1 event firing */
        sine_table[i] = (uint32_t)v;
    }
}

/* ---------------- status print (integer math, no printf float) ---------- */
static void fmt_v(char *buf, size_t n, int mv)
{
    snprintf(buf, n, "%d.%02d", mv / 1000, (mv % 1000) / 10);
}

static void print_status(void)
{
    char line[192], a[16], b[16], w[16];
    fmt_v(a, sizeof a, EXP_NODE_MVPP_FULL    * depth_pct / 100);
    fmt_v(b, sizeof b, EXP_OPAMP_MVPP_FULL   * depth_pct / 100);
    fmt_v(w, sizeof w, EXP_WINDING_MVPP_FULL * depth_pct / 100);
    snprintf(line, sizeof line,
             "depth %2d%%  duty %d-%d%%  CCR %lu-%lu  | expect ~%s Vpp R7 node, "
             "~%s Vpp per op-amp, ~%s Vpp winding\r\n",
             depth_pct, 50 - depth_pct / 2, 50 + depth_pct / 2,
             (unsigned long)sine_table[3 * SAMPLES_PER_CYCLE / 4],
             (unsigned long)sine_table[SAMPLES_PER_CYCLE / 4], a, b, w);
    uart_puts(line);
}

static void uart_puts(const char *s)
{
    HAL_UART_Transmit(&hlpuart1, (uint8_t *)s, (uint16_t)strlen(s), 100);
}

/* ---------------- sync pin from DMA half/full callbacks ---------------- */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)     /* table wrapped: new sine cycle */
        HAL_GPIO_WritePin(SYNC_PORT, SYNC_PIN, GPIO_PIN_SET);
}

void HAL_TIM_PWM_PulseFinishedHalfCpltCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)     /* half cycle */
        HAL_GPIO_WritePin(SYNC_PORT, SYNC_PIN, GPIO_PIN_RESET);
}

/* ---------------- clock: HSI16 -> 170 MHz ---------------- */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

    osc.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState            = RCC_HSI_ON;
    osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc.PLL.PLLState        = RCC_PLL_ON;
    osc.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
    osc.PLL.PLLM            = RCC_PLLM_DIV4;    /* 16/4  = 4 MHz   */
    osc.PLL.PLLN            = 85;               /* 4*85  = 340 MHz */
    osc.PLL.PLLP            = RCC_PLLP_DIV2;
    osc.PLL.PLLQ            = RCC_PLLQ_DIV2;
    osc.PLL.PLLR            = RCC_PLLR_DIV2;    /* 340/2 = 170 MHz */
    if (HAL_RCC_OscConfig(&osc) != HAL_OK) Error_Handler();

    clk.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                         RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    clk.APB2CLKDivider = RCC_HCLK_DIV1;         /* TIM1 clock = 170 MHz */
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_4) != HAL_OK) Error_Handler();
}

/* ---------------- GPIO ---------------- */
static void GPIO_Init(void)
{
    GPIO_InitTypeDef g = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOA, LED_PIN | SYNC_PIN, GPIO_PIN_RESET);
    g.Pin   = LED_PIN | SYNC_PIN;
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &g);
}

/* ---------------- LPUART1 = ST-LINK VCP ---------------- */
static void LPUART1_Init(void)
{
    hlpuart1.Instance            = LPUART1;
    hlpuart1.Init.BaudRate       = 115200;
    hlpuart1.Init.WordLength     = UART_WORDLENGTH_8B;
    hlpuart1.Init.StopBits       = UART_STOPBITS_1;
    hlpuart1.Init.Parity         = UART_PARITY_NONE;
    hlpuart1.Init.Mode           = UART_MODE_TX_RX;
    hlpuart1.Init.HwFlowCtl      = UART_HWCONTROL_NONE;
    hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_UART_Init(&hlpuart1) != HAL_OK) Error_Handler();
}

void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    if (huart->Instance != LPUART1) return;

    RCC_PeriphCLKInitTypeDef pclk = {0};
    pclk.PeriphClockSelection = RCC_PERIPHCLK_LPUART1;
    pclk.Lpuart1ClockSelection = RCC_LPUART1CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&pclk) != HAL_OK) Error_Handler();

    __HAL_RCC_LPUART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin       = GPIO_PIN_2 | GPIO_PIN_3;
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_NOPULL;
    g.Speed     = GPIO_SPEED_FREQ_LOW;
    g.Alternate = GPIO_AF12_LPUART1;
    HAL_GPIO_Init(GPIOA, &g);
}

/* ---------------- TIM1 CH1 PWM + DMA ---------------- */
static void TIM1_Init(void)
{
    htim1.Instance               = TIM1;
    htim1.Init.Prescaler         = 0;
    htim1.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim1.Init.Period            = PWM_ARR;
    htim1.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    if (HAL_TIM_PWM_Init(&htim1) != HAL_OK) Error_Handler();

    TIM_OC_InitTypeDef oc = {0};
    oc.OCMode       = TIM_OCMODE_PWM1;
    oc.Pulse        = sine_table[0];
    oc.OCPolarity   = TIM_OCPOLARITY_HIGH;
    oc.OCNPolarity  = TIM_OCNPOLARITY_HIGH;
    oc.OCFastMode   = TIM_OCFAST_DISABLE;
    oc.OCIdleState  = TIM_OCIDLESTATE_RESET;
    oc.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    if (HAL_TIM_PWM_ConfigChannel(&htim1, &oc, TIM_CHANNEL_1) != HAL_OK)
        Error_Handler();

    /* PA8 -> TIM1_CH1 (AF6) */
    GPIO_InitTypeDef g = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    g.Pin       = GPIO_PIN_8;
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_NOPULL;
    g.Speed     = GPIO_SPEED_FREQ_HIGH;
    g.Alternate = GPIO_AF6_TIM1;
    HAL_GPIO_Init(GPIOA, &g);
}

void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM1) return;

    __HAL_RCC_TIM1_CLK_ENABLE();
    __HAL_RCC_DMAMUX1_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();

    /* CC1 compare event -> DMA writes next CCR1 value (preloaded, takes
     * effect at the next update, i.e. one new duty per PWM period). */
    hdma_tim1_ch1.Instance                 = DMA1_Channel1;
    hdma_tim1_ch1.Init.Request             = DMA_REQUEST_TIM1_CH1;
    hdma_tim1_ch1.Init.Direction           = DMA_MEMORY_TO_PERIPH;
    hdma_tim1_ch1.Init.PeriphInc           = DMA_PINC_DISABLE;
    hdma_tim1_ch1.Init.MemInc              = DMA_MINC_ENABLE;
    hdma_tim1_ch1.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
    hdma_tim1_ch1.Init.MemDataAlignment    = DMA_MDATAALIGN_WORD;
    hdma_tim1_ch1.Init.Mode                = DMA_CIRCULAR;
    hdma_tim1_ch1.Init.Priority            = DMA_PRIORITY_HIGH;
    if (HAL_DMA_Init(&hdma_tim1_ch1) != HAL_OK) Error_Handler();

    __HAL_LINKDMA(htim, hdma[TIM_DMA_ID_CC1], hdma_tim1_ch1);

    HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);
}

/* ---------------- interrupt handlers ---------------- */
void SysTick_Handler(void)          { HAL_IncTick(); }
void DMA1_Channel1_IRQHandler(void) { HAL_DMA_IRQHandler(&hdma_tim1_ch1); }

void Error_Handler(void)
{
    __disable_irq();
    for (;;)
    {
        /* fast LED blink = init error */
        HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        for (volatile uint32_t i = 0; i < 1000000u; i++) { }
    }
}
