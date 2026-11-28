#ifndef MODULENTA_UTILITY_BINARY_TO_OFFSET_I32_H
#define MODULENTA_UTILITY_BINARY_TO_OFFSET_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Encode signed binary as code = binary + offset in uint32 range.
 * False for a null output or unrepresentable code; failure writes nothing. */
bool modulenta_binary_to_offset_i32(int32_t binary, uint32_t offset, uint32_t *code);



#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_BINARY_TO_OFFSET_I32_H */
