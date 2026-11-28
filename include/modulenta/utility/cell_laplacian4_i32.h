#ifndef MODULENTA_UTILITY_CELL_LAPLACIAN4_I32_H
#define MODULENTA_UTILITY_CELL_LAPLACIAN4_I32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact four-neighbor discrete Laplacian: north+east+south+west-4*center.
 * Returns an int64 result covering the full int32 input domain. */
int64_t modulenta_cell_laplacian4_i32(int32_t center,int32_t north,int32_t east,
                               int32_t south,int32_t west);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_CELL_LAPLACIAN4_I32_H */
