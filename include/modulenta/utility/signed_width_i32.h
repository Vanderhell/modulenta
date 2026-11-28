#ifndef MODULENTA_UTILITY_SIGNED_WIDTH_I32_H
#define MODULENTA_UTILITY_SIGNED_WIDTH_I32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Minimum two's-complement bit count including sign; zero requires one bit. */
uint8_t modulenta_signed_width_i32(int32_t value);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SIGNED_WIDTH_I32_H */
