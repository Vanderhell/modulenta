#ifndef MODULENTA_UTILITY_SORT4_I32_H
#define MODULENTA_UTILITY_SORT4_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sort four caller-owned int32 values into nondecreasing order. */
bool modulenta_sort4_i32(int32_t values[4]);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SORT4_I32_H */
