#ifndef MODULENTA_UTILITY_MONOTONIC_SEARCH_I32_H
#define MODULENTA_UTILITY_MONOTONIC_SEARCH_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef bool (*modulenta_monotonic_predicate_i32)(int32_t value, void *context);
/* Find first x in inclusive [lo,hi] for which predicate(x,context) is true.
 * Predicate must be deterministic and monotone false->true. Returns API
 * success; found=false means no match. Invalid args preserve both outputs. */
bool modulenta_monotonic_search_i32(int32_t lo, int32_t hi,
                             modulenta_monotonic_predicate_i32 predicate,
                             void *context, bool *found, int32_t *first_true);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_MONOTONIC_SEARCH_I32_H */
