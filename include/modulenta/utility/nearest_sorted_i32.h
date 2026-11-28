#ifndef MODULENTA_UTILITY_NEAREST_SORTED_I32_H
#define MODULENTA_UTILITY_NEAREST_SORTED_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return index of nearest value in nondecreasing sorted[]. Equal-distance
 * ties choose the lower value; duplicates choose their first index. False on
 * empty/null input or null output; failure preserves *out_index. */
bool modulenta_nearest_sorted_i32(const int32_t *sorted, size_t count, int32_t value,
                           size_t *out_index);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_NEAREST_SORTED_I32_H */
