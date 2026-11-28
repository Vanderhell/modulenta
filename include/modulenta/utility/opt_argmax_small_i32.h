#ifndef MODULENTA_UTILITY_OPT_ARGMAX_SMALL_I32_H
#define MODULENTA_UTILITY_OPT_ARGMAX_SMALL_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return the first index of the maximum in 1..8 signed values. `index` must
 * not overlap the input array. Invalid input leaves *index unchanged. */
bool modulenta_opt_argmax_small_i32(const int32_t *values, uint8_t count,
                             uint8_t *index);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_OPT_ARGMAX_SMALL_I32_H */
