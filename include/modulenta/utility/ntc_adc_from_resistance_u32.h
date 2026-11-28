#ifndef MODULENTA_UTILITY_NTC_ADC_FROM_RESISTANCE_U32_H
#define MODULENTA_UTILITY_NTC_ADC_FROM_RESISTANCE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Ratiometric divider: fixed resistor to excitation, NTC to ground, ADC at
 * midpoint. adc_full_scale is maximum code (not 2^N). Output code is rounded
 * nearest-even and may equal full-scale for a finite high resistance. */
bool modulenta_ntc_adc_from_resistance_u32(uint32_t ntc_resistance_ohm,
                                    uint32_t fixed_resistor_ohm,
                                    uint32_t adc_full_scale,
                                    uint32_t *adc_code);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_NTC_ADC_FROM_RESISTANCE_U32_H */
