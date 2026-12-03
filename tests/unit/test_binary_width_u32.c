#include <modulenta/utility/binary_width_u32.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); return 1; } } while (0)

static uint32_t next(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

static uint8_t reference(uint32_t value)
{
    uint64_t threshold = UINT64_C(1);
    uint8_t width = 0u;
    while ((uint64_t)value >= threshold) { ++width; threshold *= 2u; }
    return width;
}

int main(void)
{
    uint32_t state = UINT32_C(0xB17A4E21);
    unsigned bit, n;
    CHECK(modulenta_binary_width_u32(0u) == 0u);
    CHECK(modulenta_binary_width_u32(UINT32_MAX) == 32u);
    for (bit = 0u; bit < 32u; ++bit) {
        const uint32_t edge = UINT32_C(1) << bit;
        CHECK(modulenta_binary_width_u32(edge) == bit + 1u);
        CHECK(modulenta_binary_width_u32(edge - 1u) == bit);
    }
    for (n = 0u; n < 100000u; ++n) {
        const uint32_t value = next(&state);
        CHECK(modulenta_binary_width_u32(value) == reference(value));
    }
    return 0;
}
