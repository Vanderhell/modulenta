#include <modulenta/utility/binary_width_u32.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const uint32_t value = UINT32_C(12345);
    const uint8_t width = modulenta_binary_width_u32(value);
    printf("value=%" PRIu32 " significant_bits=%u\n", value, (unsigned)width);
    return width == 14u ? 0 : 1;
}
