#include <modulenta/utility/decimal_digit_count_u64.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); return 1; } } while (0)

static const uint64_t powers10[] = {
    UINT64_C(10), UINT64_C(100), UINT64_C(1000), UINT64_C(10000),
    UINT64_C(100000), UINT64_C(1000000), UINT64_C(10000000),
    UINT64_C(100000000), UINT64_C(1000000000), UINT64_C(10000000000),
    UINT64_C(100000000000), UINT64_C(1000000000000),
    UINT64_C(10000000000000), UINT64_C(100000000000000),
    UINT64_C(1000000000000000), UINT64_C(10000000000000000),
    UINT64_C(100000000000000000), UINT64_C(1000000000000000000),
    UINT64_C(10000000000000000000)
};

static uint32_t next(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

static uint8_t reference(uint64_t value)
{
    uint8_t digits = 1u;
    size_t i;
    for (i = 0u; i < sizeof powers10 / sizeof powers10[0]; ++i)
        if (value >= powers10[i]) ++digits;
    return digits;
}

int main(void)
{
    uint32_t state = UINT32_C(0xDEC1A1D5);
    unsigned n;
    size_t i;
    CHECK(modulenta_decimal_digit_count_u64(0u) == 1u);
    CHECK(modulenta_decimal_digit_count_u64(UINT64_MAX) == 20u);
    for (i = 0u; i < sizeof powers10 / sizeof powers10[0]; ++i) {
        CHECK(modulenta_decimal_digit_count_u64(powers10[i] - 1u) == i + 1u);
        CHECK(modulenta_decimal_digit_count_u64(powers10[i]) == i + 2u);
    }
    for (n = 0u; n < 100000u; ++n) {
        const uint64_t value = ((uint64_t)next(&state) << 32) | next(&state);
        CHECK(modulenta_decimal_digit_count_u64(value) == reference(value));
    }
    return 0;
}
