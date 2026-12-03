#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include <modulenta/utility/accumulate_product_i32.h>
#include <modulenta/utility/accumulate_square_i32.h>
#include <modulenta/utility/adc_oversample_accumulate_u32.h>
#include <modulenta/utility/approx_uniform_knots_u32.h>
#include <modulenta/utility/arithmetic_sequence_sum_i32.h>
#include <modulenta/utility/binary_centroid_accum_i32.h>
#include <modulenta/utility/binary_majority3x3_u32.h>
#include <modulenta/utility/binary_run_horizontal_u32.h>
#include <modulenta/utility/binary_to_offset_i32.h>
#include <modulenta/utility/binary_width_u32.h>
#include <modulenta/utility/bswap64_u64.h>
#include <modulenta/utility/calibrate_piecewise_i32.h>
#include <modulenta/utility/cell_laplacian4_i32.h>
#include <modulenta/utility/cell_laplacian8_i32.h>
#include <modulenta/utility/counter_hysteretic_u32.h>
#include <modulenta/utility/decimal_digit_count_u64.h>
#include <modulenta/utility/lcg_jump_u32.h>
#include <modulenta/utility/lower_bound_i32.h>
#include <modulenta/utility/majority_decode3_u32.h>
#include <modulenta/utility/midpoint_u64_safe.h>
#include <modulenta/utility/monotonic_search_i32.h>
#include <modulenta/utility/nearest_sorted_i32.h>
#include <modulenta/utility/ntc_adc_from_resistance_u32.h>
#include <modulenta/utility/offset_to_binary_i32.h>
#include <modulenta/utility/opt_argmax_small_i32.h>
#include <modulenta/utility/opt_argmin_small_i32.h>
#include <modulenta/utility/round_robin_next_u32.h>
#include <modulenta/utility/sensor_disagreement_i32.h>
#include <modulenta/utility/signed_width_i32.h>
#include <modulenta/utility/sort3_i32.h>
#include <modulenta/utility/sort4_i32.h>
#include <modulenta/utility/sort5_i32.h>
#include <modulenta/utility/sort6_i32.h>
#include <modulenta/utility/sort8_i32.h>
#include <modulenta/utility/span_overlap_u32.h>
#include <modulenta/utility/splitmix32_step.h>
#include <modulenta/utility/state_onehot_check_u32.h>
#include <modulenta/utility/state_onehot_encode_u32.h>
#include <modulenta/utility/state_onehot_index_u32.h>
#include <modulenta/utility/stride_offset_u32.h>
#include <modulenta/utility/table_nearest_index_i32.h>
#include <modulenta/utility/table_validate_sorted_i32.h>
#include <modulenta/utility/token_bucket_consume_u32.h>
#include <modulenta/utility/token_bucket_refill_u32.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
    return 1; \
} } while (0)

static bool predicate_at_or_above(int32_t value, void *context)
{
    return value >= *(const int32_t *)context;
}

static uint32_t next_u32(uint32_t *state)
{
    uint32_t value = *state;
    value ^= value << 13;
    value ^= value >> 17;
    value ^= value << 5;
    *state = value;
    return value;
}

static uint32_t reference_ntc_code(uint32_t resistance, uint32_t fixed, uint32_t full_scale)
{
    const uint64_t numerator = (uint64_t)full_scale * resistance;
    const uint64_t denominator = (uint64_t)fixed + resistance;
    uint64_t quotient = numerator / denominator;
    const uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return (uint32_t)quotient;
}

int main(void)
{
    int64_t signed_acc = INT64_MAX;
    uint64_t unsigned_acc = UINT64_MAX;
    uint64_t sum_u64 = 0u;
    int64_t series = 0;
    uint32_t out_u32 = UINT32_C(0xA5A5A5A5), other_u32;
    int32_t out_i32 = 123;
    size_t out_size = 99u;
    uint8_t out_u8 = 99u;
    uint32_t knots[5] = {0u, 0u, 0u, 0u, 0u};
    uint8_t row[] = {0u, 1u, 2u, 0u, 1u};
    uint32_t run = 99u;
    modulenta_binary_centroid_accum_i32_state centroid = {0, 0, 0u};
    modulenta_calibration_point_i32 points[] = {{0, 0}, {10, 100}};
    modulenta_counter_hysteretic_state counter = {0u, false};
    int32_t sorted[] = {INT32_MIN, -4, -4, 0, INT32_MAX};
    int32_t data3[] = {INT32_MAX, 0, INT32_MIN};
    int32_t data4[] = {4, 1, 3, 2};
    int32_t data5[] = {5, 4, 3, 2, 1};
    int32_t data6[] = {6, 5, 4, 3, 2, 1};
    int32_t data8[] = {8, 7, 6, 5, 4, 3, 2, 1};
    int32_t unsorted[] = {2, 1, 3};
    int32_t threshold = 37;
    bool found = false;
    modulenta_splitmix32_step_result mixed;

    /* Accumulators, overflow-atomic failure, and full-width arithmetic. */
    CHECK(modulenta_accumulate_product_i32(INT32_MIN, INT32_MIN, &signed_acc) == false);
    CHECK(signed_acc == INT64_MAX);
    signed_acc = 0;
    CHECK(modulenta_accumulate_product_i32(INT32_MIN, INT32_MAX, &signed_acc));
    CHECK(signed_acc == -INT64_C(4611686016279904256));
    CHECK(!modulenta_accumulate_product_i32(1, 1, NULL));
    CHECK(!modulenta_accumulate_square_i32(INT32_MIN, &unsigned_acc) && unsigned_acc == UINT64_MAX);
    unsigned_acc = 0u;
    CHECK(modulenta_accumulate_square_i32(INT32_MIN, &unsigned_acc));
    CHECK(unsigned_acc == UINT64_C(4611686018427387904));
    CHECK(modulenta_adc_oversample_accumulate_u32(UINT32_MAX, &sum_u64) && sum_u64 == UINT32_MAX);
    CHECK(!modulenta_adc_oversample_accumulate_u32(1u, NULL));
    CHECK(modulenta_arithmetic_sequence_sum_i32(-2, 1, 5u, &series) && series == 0);
    CHECK(!modulenta_arithmetic_sequence_sum_i32(INT32_MAX, 1, 2u, &series) && series == 0);
    CHECK(modulenta_arithmetic_sequence_sum_i32(7, INT32_MAX, 0u, &series) && series == 0);

    /* Geometry, encoding, image and calibration helpers. */
    CHECK(modulenta_approx_uniform_knots_u32(9u, 5u, knots));
    CHECK(knots[0] == 0u && knots[1] == 2u && knots[2] == 4u && knots[3] == 6u && knots[4] == 8u);
    CHECK(!modulenta_approx_uniform_knots_u32(1u, 1u, knots));
    CHECK(modulenta_binary_centroid_accum_i32(&centroid, INT32_MIN, INT32_MAX));
    CHECK(centroid.sum_x == INT32_MIN && centroid.sum_y == INT32_MAX && centroid.count == 1u);
    CHECK(!modulenta_binary_centroid_accum_i32(NULL, 0, 0));
    CHECK(modulenta_binary_majority3x3_u32(UINT32_C(0x1FF), &out_u32) && out_u32 == 1u);
    CHECK(!modulenta_binary_majority3x3_u32(UINT32_C(0x200), &out_u32));
    CHECK(modulenta_binary_run_horizontal_u32(row, 5u, 1u, &run) && run == 2u);
    run = 99u;
    CHECK(!modulenta_binary_run_horizontal_u32(row, 5u, 6u, &run) && run == 99u);
    CHECK(modulenta_binary_to_offset_i32(INT32_MIN, UINT32_C(0x80000000), &out_u32) && out_u32 == 0u);
    CHECK(!modulenta_binary_to_offset_i32(INT32_MAX, UINT32_MAX, &out_u32));
    CHECK(modulenta_offset_to_binary_i32(0u, UINT32_C(0x80000000), &out_i32) && out_i32 == INT32_MIN);
    CHECK(!modulenta_offset_to_binary_i32(UINT32_MAX, 0u, &out_i32));
    CHECK(modulenta_binary_width_u32(0u) == 0u && modulenta_binary_width_u32(UINT32_MAX) == 32u);
    CHECK(modulenta_bswap64_u64(UINT64_C(0x0123456789ABCDEF)) == UINT64_C(0xEFCDAB8967452301));
    CHECK(modulenta_calibrate_piecewise_i32(points, 2u, 5, &out_i32) && out_i32 == 50);
    CHECK(modulenta_calibrate_piecewise_i32(points, 2u, INT32_MAX, &out_i32) && out_i32 == 100);
    CHECK(!modulenta_calibrate_piecewise_i32(points, 1u, 5, &out_i32));
    CHECK(modulenta_cell_laplacian4_i32(0, 1, 2, 3, 4) == 10);
    CHECK(modulenta_cell_laplacian4_i32(INT32_MIN, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX) == INT64_C(17179869180));
    CHECK(modulenta_cell_laplacian8_i32(0, 1, 2, 3, 4, 5, 6, 7, 8) == 36);
    CHECK(modulenta_cell_laplacian8_i32(INT32_MIN, INT32_MAX, INT32_MAX, INT32_MAX,
                                  INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX,
                                  INT32_MAX) == INT64_C(34359738360));
    CHECK(modulenta_counter_hysteretic_u32(true, 2u, 3u, &counter) && counter.count == 1u && !counter.active);
    CHECK(modulenta_counter_hysteretic_u32(true, 2u, 3u, &counter) && counter.count == 2u && !counter.active);
    CHECK(modulenta_counter_hysteretic_u32(true, 2u, 3u, &counter) && counter.count == 3u && counter.active);
    CHECK(modulenta_counter_hysteretic_u32(false, 2u, 3u, &counter) && counter.count == 2u && !counter.active);
    CHECK(modulenta_decimal_digit_count_u64(0u) == 1u);
    CHECK(modulenta_decimal_digit_count_u64(UINT64_MAX) == 20u);

    /* Deterministic state helpers and integer search. */
    CHECK(modulenta_lcg_jump_u32(1u, 1664525u, 1013904223u, 0u) == 1u);
    other_u32 = 1u;
    other_u32 = other_u32 * 1664525u + 1013904223u;
    CHECK(modulenta_lcg_jump_u32(1u, 1664525u, 1013904223u, 1u) == other_u32);
    CHECK(modulenta_lower_bound_i32(sorted, 5u, -4, &out_size) && out_size == 1u);
    CHECK(modulenta_lower_bound_i32(NULL, 0u, 4, &out_size) && out_size == 0u);
    CHECK(!modulenta_lower_bound_i32(NULL, 1u, 4, &out_size) && out_size == 0u);
    CHECK(modulenta_majority_decode3_u32(UINT32_C(0xAAAAAAAA), UINT32_C(0xAAAAAAAA), UINT32_C(0x55555555)) == UINT32_C(0xAAAAAAAA));
    CHECK(modulenta_midpoint_u64_safe(0u, UINT64_MAX) == UINT64_MAX / 2u);
    CHECK(modulenta_monotonic_search_i32(INT32_MIN, INT32_MAX, predicate_at_or_above,
                                  &threshold, &found, &out_i32));
    CHECK(found && out_i32 == threshold);
    CHECK(modulenta_nearest_sorted_i32(sorted, 5u, -3, &out_size) && out_size == 1u);
    CHECK(!modulenta_nearest_sorted_i32(NULL, 0u, 0, &out_size) && out_size == 1u);
    CHECK(modulenta_ntc_adc_from_resistance_u32(10000u, 10000u, 4095u, &out_u32) && out_u32 == 2048u);
    CHECK(!modulenta_ntc_adc_from_resistance_u32(1u, 0u, 4095u, &out_u32));
    CHECK(modulenta_opt_argmax_small_i32(sorted, 5u, &out_u8) && out_u8 == 4u);
    CHECK(modulenta_opt_argmin_small_i32(sorted, 5u, &out_u8) && out_u8 == 0u);
    CHECK(modulenta_round_robin_next_u32(UINT32_MAX, UINT32_MAX, &out_u32) == false);
    CHECK(modulenta_round_robin_next_u32(2u, 3u, &out_u32) && out_u32 == 0u);
    CHECK(modulenta_sensor_disagreement_i32(INT32_MIN, INT32_MAX, &out_u32) && out_u32 == UINT32_MAX);
    CHECK(modulenta_signed_width_i32(0) == 1u);
    CHECK(modulenta_signed_width_i32(INT32_MIN) == 32u && modulenta_signed_width_i32(INT32_MAX) == 32u);

    /* Sorts, spans, bit state, indexing, table contracts and token bucket. */
    CHECK(modulenta_sort3_i32(data3) && data3[0] == INT32_MIN && data3[2] == INT32_MAX);
    CHECK(modulenta_sort4_i32(data4) && data4[0] == 1 && data4[3] == 4);
    CHECK(modulenta_sort5_i32(data5) && data5[0] == 1 && data5[4] == 5);
    CHECK(modulenta_sort6_i32(data6) && data6[0] == 1 && data6[5] == 6);
    CHECK(modulenta_sort8_i32(data8) && data8[0] == 1 && data8[7] == 8);
    CHECK(modulenta_span_overlap_u32(10u, 5u, 14u, 3u));
    CHECK(!modulenta_span_overlap_u32(UINT32_MAX - 1u, 4u, UINT32_MAX - 1u, 4u));
    mixed = modulenta_splitmix32_step(0u);
    CHECK(mixed.state != 0u && mixed.output != 0u);
    CHECK(!modulenta_state_onehot_check_u32(0u) && modulenta_state_onehot_check_u32(UINT32_C(0x80000000)));
    CHECK(modulenta_state_onehot_encode_u32(31u, &out_u32) && out_u32 == UINT32_C(0x80000000));
    CHECK(!modulenta_state_onehot_encode_u32(32u, &out_u32));
    CHECK(modulenta_state_onehot_index_u32(UINT32_C(0x80000000), &out_u8) && out_u8 == 31u);
    CHECK(!modulenta_state_onehot_index_u32(3u, &out_u8));
    CHECK(modulenta_stride_offset_u32(3u, 4u, &out_u32) && out_u32 == 12u);
    CHECK(!modulenta_stride_offset_u32(UINT32_MAX, 2u, &out_u32));
    CHECK(modulenta_table_nearest_index_i32(sorted, 5u, -3, &out_size) && out_size == 1u);
    CHECK(modulenta_table_validate_sorted_i32(sorted, 5u));
    CHECK(modulenta_table_validate_sorted_i32(NULL, 0u));
    CHECK(!modulenta_table_validate_sorted_i32(unsorted, 3u));
    CHECK(modulenta_token_bucket_consume_u32(7u, 7u, &out_u32) && out_u32 == 0u);
    out_u32 = 77u;
    CHECK(!modulenta_token_bucket_consume_u32(2u, 3u, &out_u32) && out_u32 == 77u);
    CHECK(modulenta_token_bucket_refill_u32(2u, UINT32_MAX, UINT32_MAX, 20u, &out_u32) && out_u32 == 20u);

    {
        uint32_t bit;
        out_u8 = 91u;
        CHECK(!modulenta_state_onehot_index_u32(3u, &out_u8) && out_u8 == 91u);
        out_u32 = 91u;
        CHECK(!modulenta_state_onehot_encode_u32(32u, &out_u32) && out_u32 == 91u);
        CHECK(!modulenta_state_onehot_encode_u32(0u, NULL));
        for (bit = 0u; bit < 32u; ++bit) {
            const uint32_t value = UINT32_C(1) << bit;
            CHECK(modulenta_state_onehot_check_u32(value));
            CHECK(modulenta_state_onehot_index_u32(value, &out_u8) && out_u8 == bit);
            CHECK(modulenta_state_onehot_encode_u32((uint8_t)bit, &out_u32) && out_u32 == value);
        }
        CHECK(!modulenta_state_onehot_check_u32(UINT32_C(0x80000001)));
        CHECK(!modulenta_state_onehot_index_u32(0u, &out_u8) && out_u8 == 31u);
    }
    {
        uint32_t random_state = UINT32_C(0x3511B17);
        uint32_t iteration;
        for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
            uint8_t sample[32];
            const uint32_t width = 1u + next_u32(&random_state) % 32u;
            const uint32_t start = next_u32(&random_state) % (width + 1u);
            uint32_t expected = 0u;
            uint32_t actual = UINT32_C(0xA5A5A5A5);
            uint32_t x;
            for (x = 0u; x < width; ++x) sample[x] = (uint8_t)next_u32(&random_state);
            x = start;
            while (x < width && sample[x] != 0u) { ++expected; ++x; }
            CHECK(modulenta_binary_run_horizontal_u32(sample, width, start, &actual));
            CHECK(actual == expected);
        }
        out_u32 = 77u;
        CHECK(!modulenta_binary_run_horizontal_u32(row, 0u, 0u, &out_u32) && out_u32 == 77u);
        CHECK(!modulenta_binary_run_horizontal_u32(row, 5u, 6u, &out_u32) && out_u32 == 77u);
        CHECK(!modulenta_binary_run_horizontal_u32(NULL, 5u, 0u, &out_u32) && out_u32 == 77u);
    }
    {
        uint32_t random_state = UINT32_C(0xC37A01);
        uint32_t iteration;
        modulenta_binary_centroid_accum_i32_state state = {0, 0, 0u};
        int64_t expected_x = 0, expected_y = 0;
        for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
            const int32_t x = (int32_t)(next_u32(&random_state) % 2000001u) - 1000000;
            const int32_t y = (int32_t)(next_u32(&random_state) % 2000001u) - 1000000;
            CHECK(modulenta_binary_centroid_accum_i32(&state, x, y));
            expected_x += x; expected_y += y;
            CHECK(state.sum_x == expected_x && state.sum_y == expected_y &&
                  state.count == iteration + 1u);
        }
        state.sum_x = INT64_MAX; state.sum_y = INT64_MIN; state.count = UINT32_MAX;
        CHECK(!modulenta_binary_centroid_accum_i32(&state, 1, -1));
        CHECK(state.sum_x == INT64_MAX && state.sum_y == INT64_MIN && state.count == UINT32_MAX);
    }
    {
        uint32_t random_state = UINT32_C(0x3802ADC);
        uint32_t iteration;
        for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
            const uint32_t resistance = next_u32(&random_state);
            const uint32_t fixed = 1u + next_u32(&random_state);
            const uint32_t full_scale = 1u + next_u32(&random_state);
            uint32_t actual = UINT32_C(0xA5A5A5A5);
            const uint32_t expected = reference_ntc_code(resistance, fixed, full_scale);
            CHECK(modulenta_ntc_adc_from_resistance_u32(resistance, fixed, full_scale, &actual));
            CHECK(actual == expected && actual <= full_scale);
        }
        out_u32 = 77u;
        CHECK(!modulenta_ntc_adc_from_resistance_u32(1u, 0u, 4095u, &out_u32) && out_u32 == 77u);
        CHECK(!modulenta_ntc_adc_from_resistance_u32(1u, 1u, 0u, &out_u32) && out_u32 == 77u);
        CHECK(!modulenta_ntc_adc_from_resistance_u32(1u, 1u, 1u, NULL));
    }

    puts("all 44 public API entries: boundary and differential checks PASS");
    return 0;
}
