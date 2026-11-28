#ifndef MODULENTA_UTILITY_ROUND_ROBIN_NEXT_U32_H
#define MODULENTA_UTILITY_ROUND_ROBIN_NEXT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Advance a valid index in [0,count), wrapping to zero; reject invalid state. */
bool modulenta_round_robin_next_u32(uint32_t current, uint32_t count,
                             uint32_t *next);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_ROUND_ROBIN_NEXT_U32_H */
