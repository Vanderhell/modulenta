#ifndef MODULENTA_UTILITY_DECIMAL_DIGIT_COUNT_U64_H
#define MODULENTA_UTILITY_DECIMAL_DIGIT_COUNT_U64_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the number of base-10 digits; zero has one digit. */
uint8_t modulenta_decimal_digit_count_u64(uint64_t value);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_DECIMAL_DIGIT_COUNT_U64_H */
