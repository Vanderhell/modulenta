#ifndef MODULENTA_UTILITY_ARITHMETIC_SEQUENCE_SUM_I32_H
#define MODULENTA_UTILITY_ARITHMETIC_SEQUENCE_SUM_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sum count terms start + i*step, i=0..count-1. Every term must fit int32.
 * Returns exact int64 sum; count zero returns zero. False leaves sum unchanged. */
bool modulenta_arithmetic_sequence_sum_i32(int32_t start, int32_t step, uint32_t count, int64_t *sum);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_ARITHMETIC_SEQUENCE_SUM_I32_H */
