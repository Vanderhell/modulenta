#ifndef MODULENTA_UTILITY_ACCUMULATE_PRODUCT_I32_H
#define MODULENTA_UTILITY_ACCUMULATE_PRODUCT_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Add a*b exactly to *accumulator; signed overflow leaves it unchanged. */
bool modulenta_accumulate_product_i32(int32_t a, int32_t b, int64_t *accumulator);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_ACCUMULATE_PRODUCT_I32_H */
