#include <modulenta/utility/monotonic_search_i32.h>

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", \
                      __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint32_t state = UINT32_C(0x8459b3d1);

static uint32_t next_u32(void)
{
    state ^= state << 13u;
    state ^= state >> 17u;
    state ^= state << 5u;
    return state;
}

static int32_t from_bits(uint32_t bits)
{
    return bits <= (uint32_t)INT32_MAX
        ? (int32_t)bits
        : (int32_t)((int64_t)bits - INT64_C(4294967296));
}

static bool at_or_above(int32_t value, void *context)
{
    const int32_t threshold = *(const int32_t *)context;
    return value >= threshold;
}

int main(void)
{
    static const int32_t boundaries[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    size_t i, j;
    uint32_t n;

    for (i = 0u; i < sizeof boundaries / sizeof boundaries[0]; ++i) {
        for (j = 0u; j < sizeof boundaries / sizeof boundaries[0]; ++j) {
            int32_t lo = boundaries[i], hi = boundaries[j];
            int32_t threshold = boundaries[(i + j) %
                (sizeof boundaries / sizeof boundaries[0])];
            bool found = false;
            int32_t first = INT32_C(0x12345678);
            if (lo > hi) {
                const int32_t tmp = lo;
                lo = hi;
                hi = tmp;
            }
            CHECK(modulenta_monotonic_search_i32(lo, hi, at_or_above,
                                                  &threshold, &found, &first));
            CHECK(found == (threshold <= hi));
            if (found) CHECK(first == (threshold <= lo ? lo : threshold));
        }
    }

    for (n = 0u; n < 100000u; ++n) {
        int32_t lo = from_bits(next_u32());
        int32_t hi = from_bits(next_u32());
        int32_t threshold = from_bits(next_u32());
        bool found = false;
        int32_t first = INT32_C(0x12345678);
        if (lo > hi) {
            const int32_t tmp = lo;
            lo = hi;
            hi = tmp;
        }
        CHECK(modulenta_monotonic_search_i32(lo, hi, at_or_above,
                                              &threshold, &found, &first));
        CHECK(found == (threshold <= hi));
        if (found) CHECK(first == (threshold <= lo ? lo : threshold));
    }

    {
        bool found = true;
        int32_t first = 77;
        int32_t threshold = 0;
        CHECK(!modulenta_monotonic_search_i32(1, 0, at_or_above,
                                               &threshold, &found, &first));
        CHECK(found && first == 77);
        CHECK(!modulenta_monotonic_search_i32(0, 1, NULL,
                                               &threshold, &found, &first));
        CHECK(found && first == 77);
        CHECK(!modulenta_monotonic_search_i32(0, 1, at_or_above,
                                               &threshold, NULL, &first));
        CHECK(first == 77);
    }
    return 0;
}
