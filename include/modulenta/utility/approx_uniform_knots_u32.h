#ifndef MODULENTA_UTILITY_APPROX_UNIFORM_KNOTS_U32_H
#define MODULENTA_UTILITY_APPROX_UNIFORM_KNOTS_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Fill knot_count strictly increasing sample indices spanning
 * [0, sample_count - 1], distributed by floor(i*(sample_count-1)/
 * (knot_count-1)). Requires 2 <= knot_count <= sample_count. */
bool modulenta_approx_uniform_knots_u32(uint32_t sample_count, uint32_t knot_count,
                                 uint32_t *indices);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_APPROX_UNIFORM_KNOTS_U32_H */
