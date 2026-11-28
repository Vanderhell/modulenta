#ifndef MODULENTA_UTILITY_STATE_ONEHOT_INDEX_U32_H
#define MODULENTA_UTILITY_STATE_ONEHOT_INDEX_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the index of the only set bit; reject zero and multi-bit values. */
bool modulenta_state_onehot_index_u32(uint32_t onehot_value, uint8_t *bit_index);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_STATE_ONEHOT_INDEX_U32_H */
