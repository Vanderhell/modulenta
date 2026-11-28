#ifndef MODULENTA_UTILITY_ACCUMULATE_SQUARE_I32_H
#define MODULENTA_UTILITY_ACCUMULATE_SQUARE_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Add value squared to *accumulator; overflow leaves it unchanged. */
bool modulenta_accumulate_square_i32(int32_t value, uint64_t *accumulator);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_ACCUMULATE_SQUARE_I32_H */
