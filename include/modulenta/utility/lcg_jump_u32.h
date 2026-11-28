#ifndef MODULENTA_UTILITY_LCG_JUMP_U32_H
#define MODULENTA_UTILITY_LCG_JUMP_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Advance an LCG state by `steps` transitions of
 * state = multiplier * state + increment modulo 2^32. */
uint32_t modulenta_lcg_jump_u32(uint32_t state, uint32_t multiplier, uint32_t increment, uint32_t steps);



#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_LCG_JUMP_U32_H */
