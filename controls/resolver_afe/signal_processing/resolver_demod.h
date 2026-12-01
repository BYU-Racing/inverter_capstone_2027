#ifndef RESOLVER_DEMOD_H
#define RESOLVER_DEMOD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RESOLVER_FS_HZ                1000000u
#define RESOLVER_FEXC_HZ              10000u
#define RESOLVER_SAMPLES_PER_PERIOD   (RESOLVER_FS_HZ / RESOLVER_FEXC_HZ)
#define RESOLVER_PERIODS_PER_WINDOW   3u
#define RESOLVER_WINDOW_SAMPLES       (RESOLVER_PERIODS_PER_WINDOW * RESOLVER_SAMPLES_PER_PERIOD)

#define RESOLVER_ADC_MIDSCALE         2048

#if (RESOLVER_FS_HZ % RESOLVER_FEXC_HZ) != 0
#error "Carrier period must be a whole number of samples"
#endif

/*
 * Buffer layout expected by the processing functions: RESOLVER_WINDOW_SAMPLES
 * words from ADC1/ADC2 dual simultaneous mode, SIN in bits 15:0 (master),
 * COS in bits 31:16 (slave). Word k must be at carrier phase k mod
 * RESOLVER_SAMPLES_PER_PERIOD.
 *
 * Angles are uint32_t with 2^32 = one electrical turn.
 */

void resolver_init(int32_t phase_offset_samples);

/* Not safe to call while resolver_process_window may run. */
void resolver_set_phase_offset(int32_t phase_offset_samples);

uint32_t resolver_process_window(const uint32_t *buf);

/*
 * Carrier phase shift through the AFE and resolver, in samples, for use as
 * phase_offset_samples. Run with the rotor stationary. The result is
 * ambiguous by half a carrier period (sign of the envelope is unknown), which
 * shows up as a 180 deg electrical angle offset: calibrate once, store it, and
 * do the rotor-magnet offset calibration afterwards.
 */
int32_t resolver_measure_phase_offset(const uint32_t *buf);

uint32_t resolver_get_angle(void);
uint32_t resolver_get_angle_compensated(void);
int32_t  resolver_get_dtheta(void);

#ifdef __cplusplus
}
#endif

#endif
