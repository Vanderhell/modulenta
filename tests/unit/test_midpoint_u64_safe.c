#include <modulenta/utility/midpoint_u64_safe.h>

#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "FAIL:%d: %s\n", __LINE__, #c); return 1; } } while (0)

static uint64_t state = UINT64_C(0x4272C3A10FE58B69);

static uint64_t next_u64(void)
{
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return state;
}

static uint64_t reference_midpoint(uint64_t a, uint64_t b)
{
    return a <= b ? a + (b - a) / 2u : b + (a - b) / 2u;
}

int main(void)
{
    static const uint64_t edge[] = {
        0u, 1u, 2u, UINT64_C(0x7fffffffffffffff),
        UINT64_C(0x8000000000000000), UINT64_MAX - 1u, UINT64_MAX
    };
    unsigned i, j;
    uint32_t n;

    for (i = 0u; i < (unsigned)(sizeof edge / sizeof edge[0]); ++i) {
        for (j = 0u; j < (unsigned)(sizeof edge / sizeof edge[0]); ++j) {
            CHECK(modulenta_midpoint_u64_safe(edge[i], edge[j]) ==
                  reference_midpoint(edge[i], edge[j]));
        }
    }
    for (n = 0u; n < 100000u; ++n) {
        const uint64_t a = next_u64();
        const uint64_t b = next_u64();
        CHECK(modulenta_midpoint_u64_safe(a, b) == reference_midpoint(a, b));
    }
    return 0;
}
