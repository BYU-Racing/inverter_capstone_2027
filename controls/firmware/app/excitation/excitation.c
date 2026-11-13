#include "excitation.h"
#include <math.h>

static TIM_HandleTypeDef timer;
static DMA_HandleTypeDef dma;
static uint32_t duties[EXCITATION_TABLE_SIZE];
static uint32_t dma_duties[EXCITATION_TABLE_SIZE];
static uint8_t running;


// MARK: GPIO Helper
static void pin_mode(uint32_t mode) {
    GPIO_InitTypeDef gpio = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = mode;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(GPIOA, &gpio);
}


// MARK: Public API
void Excitation_Stop(void) {
    if (timer.Instance == TIM2) {
        __HAL_TIM_DISABLE_DMA(&timer, TIM_DMA_UPDATE);
        (void)HAL_TIM_PWM_Stop(&timer, TIM_CHANNEL_1);
    }
    if (dma.Instance == DMA1_Channel2) (void)HAL_DMA_Abort(&dma);
    pin_mode(GPIO_MODE_OUTPUT_PP);
    running = 0U;
}

uint32_t Excitation_DmaError(void) {
    if (!running) return 0U;
    return __HAL_DMA_GET_FLAG(&dma, __HAL_DMA_GET_TE_FLAG_INDEX(&dma)) != 0U;
}

HAL_StatusTypeDef Excitation_Start(float modulation) {

    if (running) return HAL_BUSY;

    if (!isfinite(modulation) || modulation < 0.0f || modulation > 0.95f) // 0.95 is a safe limit for bench testing; 1.0 is theoretically possible
        return HAL_ERROR;

    RCC_ClkInitTypeDef clocks;
    uint32_t latency;
    HAL_RCC_GetClockConfig(&clocks, &latency);
    uint32_t timer_hz = HAL_RCC_GetPCLK1Freq();

    if (clocks.APB1CLKDivider != RCC_HCLK_DIV1) timer_hz *= 2U;

    /* This initial bench implementation deliberately requires 170 MHz. */
    if (timer_hz != 170000000U) return HAL_ERROR;

    pin_mode(GPIO_MODE_OUTPUT_PP);
    __HAL_RCC_TIM2_CLK_ENABLE();
    __HAL_RCC_TIM2_FORCE_RESET();
    __HAL_RCC_TIM2_RELEASE_RESET();
    __HAL_RCC_DMAMUX1_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();

    const uint32_t counts = timer_hz / EXCITATION_PWM_HZ; /* 250 */

    for (uint32_t n = 0; n < EXCITATION_TABLE_SIZE; ++n) {
        const float phase = _2PI* (float)n / EXCITATION_TABLE_SIZE;
        const float duty = 0.5f + 0.5f * modulation * sinf(phase);
        duties[n] = (uint32_t)(duty * (float)counts + 0.5f);
    }

    /* sample 0 starts active, sample 1 is preloaded. DMA writes sample 2
     * at the first update, then 3 ... 67, 0, 1, repeating. CCR preload
     * means each DMA write is used on the FOLLOWING PWM period. */
    for (uint32_t n = 0; n < EXCITATION_TABLE_SIZE; ++n)
        dma_duties[n] = duties[(n + 2U) % EXCITATION_TABLE_SIZE];

    timer.Instance = TIM2;
    timer.Init.Prescaler = 0U;
    timer.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer.Init.Period = counts - 1U;
    timer.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    if (HAL_TIM_PWM_Init(&timer) != HAL_OK) goto fail;

    TIM_OC_InitTypeDef channel = {0};
    channel.OCMode = TIM_OCMODE_PWM1;
    channel.Pulse = duties[0];
    channel.OCPolarity = TIM_OCPOLARITY_HIGH;
    channel.OCFastMode = TIM_OCFAST_DISABLE;

    if (HAL_TIM_PWM_ConfigChannel(&timer, &channel, TIM_CHANNEL_1) != HAL_OK)
        goto fail;

    TIM2->CCMR1 |= TIM_CCMR1_OC1PE;
    TIM2->CCR1 = duties[0];
    TIM2->EGR = TIM_EGR_UG; /* load PSC, ARR and sample 0 before DMA enabled */
    TIM2->SR = 0U;
    TIM2->CCR1 = duties[1];
    TIM2->CNT = 0U;

    dma.Instance = DMA1_Channel2;
    dma.Init.Request = DMA_REQUEST_TIM2_UP;
    dma.Init.Direction = DMA_MEMORY_TO_PERIPH;
    dma.Init.PeriphInc = DMA_PINC_DISABLE;
    dma.Init.MemInc = DMA_MINC_ENABLE;

    /* TIM2 has 32-bit registers; keep both transfer widths word-sized. */
    dma.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
    dma.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
    dma.Init.Mode = DMA_CIRCULAR;
    dma.Init.Priority = DMA_PRIORITY_HIGH;

    if (HAL_DMA_Init(&dma) != HAL_OK) goto fail;

    __HAL_LINKDMA(&timer, hdma[TIM_DMA_ID_UPDATE], dma);

    /* Update requests, not compare requests: one transfer EVERY PWM
     * period regardless of duty. No 680 kHz interrupt stream. */
    if (HAL_DMA_Start(&dma, (uint32_t)dma_duties, (uint32_t)&TIM2->CCR1,
                      EXCITATION_TABLE_SIZE) != HAL_OK) goto fail;

    pin_mode(GPIO_MODE_AF_PP);
    __HAL_TIM_ENABLE_DMA(&timer, TIM_DMA_UPDATE);

    if (HAL_TIM_PWM_Start(&timer, TIM_CHANNEL_1) != HAL_OK) goto fail;
    
    running = 1U;
    return HAL_OK;
fail:
    Excitation_Stop();
    return HAL_ERROR;
}
