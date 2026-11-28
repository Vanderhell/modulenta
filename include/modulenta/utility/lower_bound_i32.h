#ifndef MODULENTA_UTILITY_LOWER_BOUND_I32_H
#define MODULENTA_UTILITY_LOWER_BOUND_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* First index i with sorted[i] >= value, or count if none. Input must be
 * nondecreasing. Null sorted is valid only for count==0; failure preserves out. */
bool modulenta_lower_bound_i32(const int32_t *sorted, size_t count, int32_t value,
                        size_t *out_index);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_LOWER_BOUND_I32_H */
