#ifndef MODULENTA_UTILITY_BINARY_CENTROID_ACCUM_I32_H
#define MODULENTA_UTILITY_BINARY_CENTROID_ACCUM_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { int64_t sum_x; int64_t sum_y; uint32_t count; } modulenta_binary_centroid_accum_i32_state;
/* Zero-initialize; each update adds one foreground pixel coordinate. Sums/count
 * encode the exact rational centroid; false leaves state unchanged. */
bool modulenta_binary_centroid_accum_i32(modulenta_binary_centroid_accum_i32_state *state,
                                  int32_t x, int32_t y);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_BINARY_CENTROID_ACCUM_I32_H */
