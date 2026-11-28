#ifndef MODULENTA_UTILITY_SORT5_I32_H
#define MODULENTA_UTILITY_SORT5_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sort five caller-owned int32 values into nondecreasing order. */
bool modulenta_sort5_i32(int32_t values[5]);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SORT5_I32_H */
