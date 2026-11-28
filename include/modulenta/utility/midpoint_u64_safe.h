#ifndef MODULENTA_UTILITY_MIDPOINT_U64_SAFE_H
#define MODULENTA_UTILITY_MIDPOINT_U64_SAFE_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return floor((a+b)/2) without overflowing the uint64 domain. */
uint64_t modulenta_midpoint_u64_safe(uint64_t a, uint64_t b);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_MIDPOINT_U64_SAFE_H */
