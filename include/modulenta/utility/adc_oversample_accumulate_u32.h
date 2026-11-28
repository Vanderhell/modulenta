#ifndef MODULENTA_UTILITY_ADC_OVERSAMPLE_ACCUMULATE_U32_H
#define MODULENTA_UTILITY_ADC_OVERSAMPLE_ACCUMULATE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Add one ADC code to a caller-owned uint64 sum. Overflow/null fails atomically. */
bool modulenta_adc_oversample_accumulate_u32(uint32_t sample, uint64_t *sum);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_ADC_OVERSAMPLE_ACCUMULATE_U32_H */
