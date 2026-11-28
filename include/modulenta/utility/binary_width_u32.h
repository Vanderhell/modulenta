#ifndef MODULENTA_UTILITY_BINARY_WIDTH_U32_H
#define MODULENTA_UTILITY_BINARY_WIDTH_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the number of significant binary digits; zero has width zero. */
uint8_t modulenta_binary_width_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_BINARY_WIDTH_U32_H */
