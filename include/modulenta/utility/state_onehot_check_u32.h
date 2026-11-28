#ifndef MODULENTA_UTILITY_STATE_ONEHOT_CHECK_U32_H
#define MODULENTA_UTILITY_STATE_ONEHOT_CHECK_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return true iff exactly one bit is set; zero is not one-hot. */
bool modulenta_state_onehot_check_u32(uint32_t value);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_STATE_ONEHOT_CHECK_U32_H */
