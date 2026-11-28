#ifndef MODULENTA_UTILITY_SORT6_I32_H
#define MODULENTA_UTILITY_SORT6_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sort six caller-owned int32 values into nondecreasing order. */
bool modulenta_sort6_i32(int32_t values[6]);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SORT6_I32_H */
