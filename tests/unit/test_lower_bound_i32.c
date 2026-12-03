#include <modulenta/utility/lower_bound_i32.h>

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

static uint32_t state = UINT32_C(0x84a1c37d);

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

static size_t linear_lower_bound(const int32_t *values, size_t count,
                                 int32_t value)
{
    size_t i = 0u;
    while (i < count && values[i] < value) ++i;
    return i;
}

static int check_table(const int32_t *values, size_t count, int32_t query)
{
    size_t actual = SIZE_MAX;
    const size_t expected = linear_lower_bound(values, count, query);
    return modulenta_lower_bound_i32(values, count, query, &actual) &&
           actual == expected;
}

int main(void)
{
    int32_t values[64];
    size_t n, i;
    uint32_t case_index;

    /* Exhaust all nondecreasing arrays of length 0..6 over {-2..2}. */
    for (n = 0u; n <= 6u; ++n) {
        uint32_t combinations = 1u;
        uint32_t code;
        for (i = 0u; i < n; ++i) combinations *= 5u;
        for (code = 0u; code < combinations; ++code) {
            uint32_t digits = code;
            int sorted = 1;
            for (i = 0u; i < n; ++i) {
                values[i] = (int32_t)(digits % 5u) - 2;
                digits /= 5u;
                if (i != 0u && values[i] < values[i - 1u]) sorted = 0;
            }
            if (!sorted) continue;
            for (i = 0u; i <= 6u; ++i) {
                CHECK(check_table(values, n, (int32_t)i - 3));
            }
        }
    }

    /* Deterministic full-width queries against an independent linear scan. */
    for (case_index = 0u; case_index < 100000u; ++case_index) {
        const size_t count = (size_t)(next_u32() % 64u) + 1u;
        const int32_t query = from_bits(next_u32());
        int32_t value = INT32_MIN;
        for (i = 0u; i < count; ++i) {
            const uint32_t step = next_u32() & UINT32_C(0x0000ffff);
            const int64_t next = (int64_t)value + step;
            value = next > INT32_MAX ? INT32_MAX : (int32_t)next;
            values[i] = value;
        }
        CHECK(check_table(values, count, query));
    }

    {
        size_t sentinel = 123u;
        CHECK(!modulenta_lower_bound_i32(NULL, 1u, 0, &sentinel));
        CHECK(sentinel == 123u);
        CHECK(!modulenta_lower_bound_i32(values, 0u, 0, NULL));
        CHECK(modulenta_lower_bound_i32(NULL, 0u, INT32_MIN, &sentinel));
        CHECK(sentinel == 0u);
    }
    return 0;
}
