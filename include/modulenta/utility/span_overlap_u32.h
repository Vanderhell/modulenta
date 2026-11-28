#ifndef MODULENTA_UTILITY_SPAN_OVERLAP_U32_H
#define MODULENTA_UTILITY_SPAN_OVERLAP_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Test overlap of two valid half-open spans; empty/overflowing spans do not overlap. */
bool modulenta_span_overlap_u32(uint32_t a_start, uint32_t a_length,
                         uint32_t b_start, uint32_t b_length);

#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SPAN_OVERLAP_U32_H */
