#ifndef MODULENTA_UTILITY_BSWAP64_U64_H
#define MODULENTA_UTILITY_BSWAP64_U64_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Reverse the eight byte positions in a uint64 value. */
uint64_t modulenta_bswap64_u64(uint64_t value);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_BSWAP64_U64_H */
