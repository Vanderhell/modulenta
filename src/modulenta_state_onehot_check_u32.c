#include <modulenta/utility/state_onehot_check_u32.h>

bool modulenta_state_onehot_check_u32(uint32_t value)
{
    return value != 0u && (value & (value - 1u)) == 0u;
}
