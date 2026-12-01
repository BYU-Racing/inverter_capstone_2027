#include "resolver_demod.h"

#include <math.h>
#include "stm32g4xx_ll_bus.h"
#include "stm32g4xx_ll_cordic.h"

#define N RESOLVER_SAMPLES_PER_PERIOD
#define PI_F 3.14159265358979f

static int16_t sin_ref[N];
static int16_t cos_ref[N];
static uint32_t cordic_csr;

static volatile uint32_t angle;
static volatile uint32_t angle_comp;
static volatile int32_t dtheta;

static void build_ref(int16_t *table, int32_t offset, float phase0)
{
    for (uint32_t k = 0; k < N; ++k) {
        float ph = 2.0f * PI_F * (float)((int32_t)k + offset) / (float)N + phase0;
        table[k] = (int16_t)lroundf(32767.0f * sinf(ph));
    }
}

static void cordic_init(void)
{
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_CORDIC);
    LL_CORDIC_Config(CORDIC,
                     LL_CORDIC_FUNCTION_PHASE,
                     LL_CORDIC_PRECISION_6CYCLES,
                     LL_CORDIC_SCALE_0,
                     LL_CORDIC_NBWRITE_2,
                     LL_CORDIC_NBREAD_1,
                     LL_CORDIC_INSIZE_32BITS,
                     LL_CORDIC_OUTSIZE_32BITS);
    cordic_csr = CORDIC->CSR;
}

static uint64_t abs64(int64_t v)
{
    return v < 0 ? (uint64_t)0 - (uint64_t)v : (uint64_t)v;
}

/* Returns atan2(y, x) as q1.31 phase: -pi..pi maps onto the int32 range. */
static uint32_t cordic_atan2(int64_t y, int64_t x, uint32_t fallback)
{
    uint64_t ay = abs64(y);
    uint64_t ax = abs64(x);
    uint64_t mag = ay > ax ? ay : ax;
    if (mag == 0) {
        return fallback;
    }

    int shift = 34 - __builtin_clzll(mag);
    if (shift > 0) {
        y >>= shift;
        x >>= shift;
    } else {
        y = (int64_t)((uint64_t)y << -shift);
        x = (int64_t)((uint64_t)x << -shift);
    }

    CORDIC->CSR = cordic_csr;
    CORDIC->WDATA = (uint32_t)(int32_t)x;
    CORDIC->WDATA = (uint32_t)(int32_t)y;
    return CORDIC->RDATA;
}

static void demodulate(const uint32_t *buf, const int16_t *ref, int64_t *acc_sin, int64_t *acc_cos)
{
    int64_t s_acc = 0;
    int64_t c_acc = 0;

    for (uint32_t p = 0; p < RESOLVER_PERIODS_PER_WINDOW; ++p) {
        const uint32_t *w = buf + p * N;
        for (uint32_t k = 0; k < N; ++k) {
            int32_t s = (int32_t)(w[k] & 0xFFFFu) - RESOLVER_ADC_MIDSCALE;
            int32_t c = (int32_t)(w[k] >> 16) - RESOLVER_ADC_MIDSCALE;
            s_acc += (int64_t)s * ref[k];
            c_acc += (int64_t)c * ref[k];
        }
    }

    *acc_sin = s_acc;
    *acc_cos = c_acc;
}

void resolver_init(int32_t phase_offset_samples)
{
    build_ref(cos_ref, 0, PI_F / 2.0f);
    resolver_set_phase_offset(phase_offset_samples);
    cordic_init();
    angle = 0;
    angle_comp = 0;
    dtheta = 0;
}

void resolver_set_phase_offset(int32_t phase_offset_samples)
{
    build_ref(sin_ref, phase_offset_samples, 0.0f);
}

uint32_t resolver_process_window(const uint32_t *buf)
{
    int64_t x1;
    int64_t x2;
    demodulate(buf, sin_ref, &x1, &x2);

    uint32_t prev = angle;
    uint32_t now = cordic_atan2(x1, x2, prev);
    int32_t d = (int32_t)(now - prev);

    angle = now;
    dtheta = d;
    angle_comp = now + (uint32_t)(d / 2);
    return now;
}

int32_t resolver_measure_phase_offset(const uint32_t *buf)
{
    int64_t i_sin, i_cos, q_sin, q_cos;
    int16_t sin0[N];

    build_ref(sin0, 0, 0.0f);
    demodulate(buf, sin0, &i_sin, &i_cos);
    demodulate(buf, cos_ref, &q_sin, &q_cos);

    int64_t i;
    int64_t q;
    if (abs64(i_sin) + abs64(q_sin) >= abs64(i_cos) + abs64(q_cos)) {
        i = i_sin;
        q = q_sin;
    } else {
        i = i_cos;
        q = q_cos;
    }

    int32_t phase = (int32_t)cordic_atan2(q, i, 0);
    return (int32_t)(((int64_t)phase * (int64_t)N + ((int64_t)1 << 31)) >> 32);
}

uint32_t resolver_get_angle(void)
{
    return angle;
}

uint32_t resolver_get_angle_compensated(void)
{
    return angle_comp;
}

int32_t resolver_get_dtheta(void)
{
    return dtheta;
}
