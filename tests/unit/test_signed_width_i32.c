#include <modulenta/utility/signed_width_i32.h>
#include <limits.h>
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

static uint8_t reference(int32_t value)
{
    uint64_t folded = value < 0 ? (uint64_t)(-(int64_t)value - 1) : (uint64_t)value;
    uint8_t width = 1u;
    while (folded != 0u) { ++width; folded /= 2u; }
    return width;
}

static int32_t from_bits(uint32_t bits)
{
    return bits <= (uint32_t)INT32_MAX ? (int32_t)bits
        : (int32_t)((int64_t)bits - INT64_C(4294967296));
}

int main(void)
{
    uint32_t state = UINT32_C(0x51A9ED31);
    unsigned bit, n;
    CHECK(modulenta_signed_width_i32(0) == 1u);
    CHECK(modulenta_signed_width_i32(INT32_MIN) == 32u);
    CHECK(modulenta_signed_width_i32(INT32_MAX) == 32u);
    for (bit = 0u; bit < 31u; ++bit) {
        const int32_t edge = (int32_t)(UINT32_C(1) << bit);
        CHECK(modulenta_signed_width_i32(edge) == bit + 2u);
        CHECK(modulenta_signed_width_i32(-edge) == bit + 1u);
        CHECK(modulenta_signed_width_i32(-edge - 1) == bit + 2u);
    }
    for (n = 0u; n < 100000u; ++n) {
        const int32_t value = from_bits(next(&state));
        CHECK(modulenta_signed_width_i32(value) == reference(value));
    }
    return 0;
}
