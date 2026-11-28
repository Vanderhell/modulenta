#ifndef MODULENTA_UTILITY_OFFSET_TO_BINARY_I32_H
#define MODULENTA_UTILITY_OFFSET_TO_BINARY_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Decode binary = code - offset when it fits int32_t.
 * False for a null output or unrepresentable result; failure writes nothing. */
bool modulenta_offset_to_binary_i32(uint32_t code, uint32_t offset, int32_t *binary);



#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_OFFSET_TO_BINARY_I32_H */
