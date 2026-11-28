#ifndef MODULENTA_UTILITY_STATE_ONEHOT_ENCODE_U32_H
#define MODULENTA_UTILITY_STATE_ONEHOT_ENCODE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Encode a bit index from 0 through 31 as a one-hot uint32 value. */
bool modulenta_state_onehot_encode_u32(uint8_t bit_index, uint32_t *onehot_value);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_STATE_ONEHOT_ENCODE_U32_H */
