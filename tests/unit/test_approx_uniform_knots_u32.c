#include <modulenta/utility/approx_uniform_knots_u32.h>

#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "FAIL:%d: %s\n", __LINE__, #c); return 1; } } while (0)

static uint32_t state = UINT32_C(0x4373C5A1);

static uint32_t next_u32(void)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

static int check_case(uint32_t samples, uint32_t count)
{
    uint32_t indices[256];
    uint32_t i;
    if (count > 256u) return 1;
    CHECK(modulenta_approx_uniform_knots_u32(samples, count, indices));
    for (i = 0u; i < count; ++i) {
        const uint32_t expected = (uint32_t)(((uint64_t)i * (samples - 1u)) /
                                             (count - 1u));
        CHECK(indices[i] == expected);
        if (i != 0u) CHECK(indices[i] > indices[i - 1u]);
    }
    CHECK(indices[0] == 0u && indices[count - 1u] == samples - 1u);
    return 0;
}

int main(void)
{
    uint32_t samples, count, i;
    uint32_t indices[4] = { 11u, 22u, 33u, 44u };

    for (samples = 2u; samples <= 128u; ++samples) {
        for (count = 2u; count <= samples; ++count) {
            CHECK(check_case(samples, count) == 0);
        }
    }
    for (i = 0u; i < 100000u; ++i) {
        const uint32_t s = next_u32() % (UINT32_MAX - 1u) + 2u;
        const uint32_t k = 2u + next_u32() % 254u;
        CHECK(check_case(s, k <= s ? k : s) == 0);
    }
    CHECK(!modulenta_approx_uniform_knots_u32(1u, 1u, indices));
    CHECK(indices[0] == 11u && indices[1] == 22u &&
          indices[2] == 33u && indices[3] == 44u);
    CHECK(!modulenta_approx_uniform_knots_u32(10u, 1u, indices));
    CHECK(!modulenta_approx_uniform_knots_u32(10u, 11u, indices));
    CHECK(!modulenta_approx_uniform_knots_u32(10u, 2u, NULL));
    return 0;
}
