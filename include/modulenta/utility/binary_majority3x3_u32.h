#ifndef MODULENTA_UTILITY_BINARY_MAJORITY3X3_U32_H
#define MODULENTA_UTILITY_BINARY_MAJORITY3X3_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Low 9 bits encode a complete 3x3 neighborhood, row-major; output is 0/1.
 * False for high bits or null result; failure preserves *result. */
bool modulenta_binary_majority3x3_u32(uint32_t neighborhood, uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_BINARY_MAJORITY3X3_U32_H */
