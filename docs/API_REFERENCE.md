# Modulenta API reference

This reference documents all 44 callable C functions. Signatures and behavior descriptions are checked against the public headers and implementations; read the linked header for the full declaration and exact contract.

## Reading the entries
Each entry lists its public signature, implementation unit, purpose, failure behavior, and direct test coverage. All state and buffers remain caller-owned unless the signature explicitly says otherwise.

## include/modulenta/utility/accumulate_product_i32.h

**Public symbol:** modulenta_accumulate_product_i32

**Implementation unit:** src/modulenta_accumulate_product_i32.c

**Signature:** `bool modulenta_accumulate_product_i32(int32_t a, int32_t b, int64_t *accumulator);`

**Purpose and contract:** Add a*b exactly to *accumulator; signed overflow leaves it unchanged.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/accumulate_square_i32.h

**Public symbol:** modulenta_accumulate_square_i32

**Implementation unit:** src/modulenta_accumulate_square_i32.c

**Signature:** `bool modulenta_accumulate_square_i32(int32_t value, uint64_t *accumulator);`

**Purpose and contract:** Add value squared to *accumulator; overflow leaves it unchanged.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/adc_oversample_accumulate_u32.h

**Public symbol:** modulenta_adc_oversample_accumulate_u32

**Implementation unit:** src/modulenta_adc_oversample_accumulate_u32.c

**Signature:** `bool modulenta_adc_oversample_accumulate_u32(uint32_t sample, uint64_t *sum);`

**Purpose and contract:** Add one ADC code to a caller-owned uint64 sum. Overflow/null fails atomically.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/approx_uniform_knots_u32.h

**Public symbol:** modulenta_approx_uniform_knots_u32

**Implementation unit:** src/modulenta_approx_uniform_knots_u32.c

**Signature:** `bool modulenta_approx_uniform_knots_u32(uint32_t sample_count, uint32_t knot_count, uint32_t *indices);`

**Purpose and contract:** Fill knot_count strictly increasing sample indices spanning [0, sample_count - 1], distributed by floor(i*(sample_count-1)/ (knot_count-1)). Requires 2 <= knot_count <= sample_count.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/arithmetic_sequence_sum_i32.h

**Public symbol:** modulenta_arithmetic_sequence_sum_i32

**Implementation unit:** src/modulenta_arithmetic_sequence_sum_i32.c

**Signature:** `bool modulenta_arithmetic_sequence_sum_i32(int32_t start, int32_t step, uint32_t count, int64_t *sum);`

**Purpose and contract:** Sum count terms start + i*step, i=0..count-1. Every term must fit int32. Returns exact int64 sum; count zero returns zero. False leaves sum unchanged.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/binary_centroid_accum_i32.h

**Public symbol:** modulenta_binary_centroid_accum_i32

**Implementation unit:** src/modulenta_binary_centroid_accum_i32.c

**Signature:** `bool modulenta_binary_centroid_accum_i32(modulenta_binary_centroid_accum_i32_state *state, int32_t x, int32_t y);`

**Purpose and contract:** Zero-initialize; each update adds one foreground pixel coordinate. Sums/count encode the exact rational centroid; false leaves state unchanged.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/binary_majority3x3_u32.h

**Public symbol:** modulenta_binary_majority3x3_u32

**Implementation unit:** src/modulenta_binary_majority3x3_u32.c

**Signature:** `bool modulenta_binary_majority3x3_u32(uint32_t neighborhood, uint32_t *result);`

**Purpose and contract:** Low 9 bits encode a complete 3x3 neighborhood, row-major; output is 0/1. False for high bits or null result; failure preserves *result.

**Validation source:** tests/unit/test_binary_majority3x3_u32.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/binary_run_horizontal_u32.h

**Public symbol:** modulenta_binary_run_horizontal_u32

**Implementation unit:** src/modulenta_binary_run_horizontal_u32.c

**Signature:** `bool modulenta_binary_run_horizontal_u32(const uint8_t *row, uint32_t width, uint32_t start_x, uint32_t *run_length);`

**Purpose and contract:** Count consecutive nonzero row samples from start_x to the first zero or width. start_x==width returns zero. Invalid arguments preserve *run_length.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/binary_to_offset_i32.h

**Public symbol:** modulenta_binary_to_offset_i32

**Implementation unit:** src/modulenta_binary_to_offset_i32.c

**Signature:** `bool modulenta_binary_to_offset_i32(int32_t binary, uint32_t offset, uint32_t *code);`

**Purpose and contract:** Encode signed binary as code = binary + offset in uint32 range. False for a null output or unrepresentable code; failure writes nothing.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/binary_width_u32.h

**Public symbol:** modulenta_binary_width_u32

**Implementation unit:** src/modulenta_binary_width_u32.c

**Signature:** `uint8_t modulenta_binary_width_u32(uint32_t value);`

**Purpose and contract:** Return the number of significant binary digits; zero has width zero.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/bswap64_u64.h

**Public symbol:** modulenta_bswap64_u64

**Implementation unit:** src/modulenta_bswap64_u64.c

**Signature:** `uint64_t modulenta_bswap64_u64(uint64_t value);`

**Purpose and contract:** Reverse the eight byte positions in a uint64 value.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/calibrate_piecewise_i32.h

**Public symbol:** modulenta_calibrate_piecewise_i32

**Implementation unit:** src/modulenta_calibrate_piecewise_i32.c

**Signature:** `bool modulenta_calibrate_piecewise_i32(const modulenta_calibration_point_i32 *points, uint8_t count, int32_t input, int32_t *output);`

**Purpose and contract:** Piecewise-linear map, clamp beyond endpoints, nearest/ties-away rounding. Count is 2..255; input knots must be strictly increasing.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/cell_laplacian4_i32.h

**Public symbol:** modulenta_cell_laplacian4_i32

**Implementation unit:** src/modulenta_cell_laplacian4_i32.c

**Signature:** `int64_t modulenta_cell_laplacian4_i32(int32_t center,int32_t north,int32_t east, int32_t south,int32_t west);`

**Purpose and contract:** Exact four-neighbor discrete Laplacian: north+east+south+west-4*center. Returns an int64 result covering the full int32 input domain.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/cell_laplacian8_i32.h

**Public symbol:** modulenta_cell_laplacian8_i32

**Implementation unit:** src/modulenta_cell_laplacian8_i32.c

**Signature:** `int64_t modulenta_cell_laplacian8_i32(int32_t center,int32_t n,int32_t ne,int32_t e, int32_t se,int32_t s,int32_t sw,int32_t w,int32_t nw);`

**Purpose and contract:** Exact unweighted Moore-neighborhood Laplacian: sum(eight neighbors)-8*center.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/counter_hysteretic_u32.h

**Public symbol:** modulenta_counter_hysteretic_u32

**Implementation unit:** src/modulenta_counter_hysteretic_u32.c

**Signature:** `bool modulenta_counter_hysteretic_u32(bool sample, uint32_t lower, uint32_t upper, modulenta_counter_hysteretic_state *state);`

**Purpose and contract:** Integrate true samples up and false samples down; switch at separate thresholds.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/decimal_digit_count_u64.h

**Public symbol:** modulenta_decimal_digit_count_u64

**Implementation unit:** src/modulenta_decimal_digit_count_u64.c

**Signature:** `uint8_t modulenta_decimal_digit_count_u64(uint64_t value);`

**Purpose and contract:** Return the number of base-10 digits; zero has one digit.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/lcg_jump_u32.h

**Public symbol:** modulenta_lcg_jump_u32

**Implementation unit:** src/modulenta_lcg_jump_u32.c

**Signature:** `uint32_t modulenta_lcg_jump_u32(uint32_t state, uint32_t multiplier, uint32_t increment, uint32_t steps);`

**Purpose and contract:** Advance an LCG state by `steps` transitions of state = multiplier * state + increment modulo 2^32.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/lower_bound_i32.h

**Public symbol:** modulenta_lower_bound_i32

**Implementation unit:** src/modulenta_lower_bound_i32.c

**Signature:** `bool modulenta_lower_bound_i32(const int32_t *sorted, size_t count, int32_t value, size_t *out_index);`

**Purpose and contract:** First index i with sorted[i] >= value, or count if none. Input must be nondecreasing. Null sorted is valid only for count==0; failure preserves out.

**Validation source:** `tests/unit/test_lower_bound_i32.c` (exhaustive small sorted tables, 100,000 seeded cases, invalid inputs and failure preservation), plus the aggregate direct-call test.

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/majority_decode3_u32.h

**Public symbol:** modulenta_majority_decode3_u32

**Implementation unit:** src/modulenta_majority_decode3_u32.c

**Signature:** `uint32_t modulenta_majority_decode3_u32(uint32_t a, uint32_t b, uint32_t c);`

**Purpose and contract:** Bitwise majority vote among three redundant uint32_t replicas. This is not a numerical median and does not report disagreement.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/midpoint_u64_safe.h

**Public symbol:** modulenta_midpoint_u64_safe

**Implementation unit:** src/modulenta_midpoint_u64_safe.c

**Signature:** `uint64_t modulenta_midpoint_u64_safe(uint64_t a, uint64_t b);`

**Purpose and contract:** Return floor((a+b)/2) without overflowing the uint64 domain.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/monotonic_search_i32.h

**Public symbol:** modulenta_monotonic_search_i32

**Implementation unit:** src/modulenta_monotonic_search_i32.c

**Signature:** `bool modulenta_monotonic_search_i32(int32_t lo, int32_t hi, modulenta_monotonic_predicate_i32 predicate, void *context, bool *found, int32_t *first_true);`

**Purpose and contract:** Find first x in inclusive [lo,hi] for which predicate(x,context) is true. Predicate must be deterministic and monotone false->true. Returns API success; found=false means no match. Invalid args preserve both outputs.

**Validation source:** `tests/unit/test_monotonic_search_i32.c` (INT32 boundaries, 100,000 deterministic thresholds, invalid-argument output preservation).

**Test coverage:** direct known-threshold oracle checks run in Debug and Release.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/nearest_sorted_i32.h

**Public symbol:** modulenta_nearest_sorted_i32

**Implementation unit:** src/modulenta_nearest_sorted_i32.c

**Signature:** `bool modulenta_nearest_sorted_i32(const int32_t *sorted, size_t count, int32_t value, size_t *out_index);`

**Purpose and contract:** Return index of nearest value in nondecreasing sorted[]. Equal-distance ties choose the lower value; duplicates choose their first index. False on empty/null input or null output; failure preserves *out_index.

**Validation source:** tests/unit/test_existing_composition.c

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/ntc_adc_from_resistance_u32.h

**Public symbol:** modulenta_ntc_adc_from_resistance_u32

**Implementation unit:** src/modulenta_ntc_adc_from_resistance_u32.c

**Signature:** `bool modulenta_ntc_adc_from_resistance_u32(uint32_t ntc_resistance_ohm, uint32_t fixed_resistor_ohm, uint32_t adc_full_scale, uint32_t *adc_code);`

**Purpose and contract:** Ratiometric divider: fixed resistor to excitation, NTC to ground, ADC at midpoint. adc_full_scale is maximum code (not 2^N). Output code is rounded nearest-even and may equal full-scale for a finite high resistance.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/offset_to_binary_i32.h

**Public symbol:** modulenta_offset_to_binary_i32

**Implementation unit:** src/modulenta_offset_to_binary_i32.c

**Signature:** `bool modulenta_offset_to_binary_i32(uint32_t code, uint32_t offset, int32_t *binary);`

**Purpose and contract:** Decode binary = code - offset when it fits int32_t. False for a null output or unrepresentable result; failure writes nothing.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/opt_argmax_small_i32.h

**Public symbol:** modulenta_opt_argmax_small_i32

**Implementation unit:** src/modulenta_opt_argmax_small_i32.c

**Signature:** `bool modulenta_opt_argmax_small_i32(const int32_t *values, uint8_t count, uint8_t *index);`

**Purpose and contract:** Return the first index of the maximum in 1..8 signed values. `index` must not overlap the input array. Invalid input leaves *index unchanged.

**Validation source:** tests/unit/test_opt_argmax_small_i32.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/opt_argmin_small_i32.h

**Public symbol:** modulenta_opt_argmin_small_i32

**Implementation unit:** src/modulenta_opt_argmin_small_i32.c

**Signature:** `bool modulenta_opt_argmin_small_i32(const int32_t *values, uint8_t count, uint8_t *index);`

**Purpose and contract:** Return the first index of the minimum in 1..8 signed values. `index` must not overlap the input array. Invalid input leaves *index unchanged.

**Validation source:** tests/unit/test_opt_argmin_small_i32.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/round_robin_next_u32.h

**Public symbol:** modulenta_round_robin_next_u32

**Implementation unit:** src/modulenta_round_robin_next_u32.c

**Signature:** `bool modulenta_round_robin_next_u32(uint32_t current, uint32_t count, uint32_t *next);`

**Purpose and contract:** Advance a valid index in [0,count), wrapping to zero; reject invalid state.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/sensor_disagreement_i32.h

**Public symbol:** modulenta_sensor_disagreement_i32

**Implementation unit:** src/modulenta_sensor_disagreement_i32.c

**Signature:** `bool modulenta_sensor_disagreement_i32(int32_t sensor0, int32_t sensor1, uint32_t *distance);`

**Purpose and contract:** Exact absolute difference; UINT32_MAX is representable for opposite extremes.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/signed_width_i32.h

**Public symbol:** modulenta_signed_width_i32

**Implementation unit:** src/modulenta_signed_width_i32.c

**Signature:** `uint8_t modulenta_signed_width_i32(int32_t value);`

**Purpose and contract:** Minimum two's-complement bit count including sign; zero requires one bit.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/sort3_i32.h

**Public symbol:** modulenta_sort3_i32

**Implementation unit:** src/modulenta_sort3_i32.c

**Signature:** `bool modulenta_sort3_i32(int32_t values[3]);`

**Purpose and contract:** Sort three caller-owned int32 values into nondecreasing order.

**Validation source:** tests/unit/test_sort3.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/sort4_i32.h

**Public symbol:** modulenta_sort4_i32

**Implementation unit:** src/modulenta_sort4_i32.c

**Signature:** `bool modulenta_sort4_i32(int32_t values[4]);`

**Purpose and contract:** Sort four caller-owned int32 values into nondecreasing order.

**Validation source:** tests/unit/test_sort4.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/sort5_i32.h

**Public symbol:** modulenta_sort5_i32

**Implementation unit:** src/modulenta_sort5_i32.c

**Signature:** `bool modulenta_sort5_i32(int32_t values[5]);`

**Purpose and contract:** Sort five caller-owned int32 values into nondecreasing order.

**Validation source:** tests/unit/test_sort5.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/sort6_i32.h

**Public symbol:** modulenta_sort6_i32

**Implementation unit:** src/modulenta_sort6_i32.c

**Signature:** `bool modulenta_sort6_i32(int32_t values[6]);`

**Purpose and contract:** Sort six caller-owned int32 values into nondecreasing order.

**Validation source:** tests/unit/test_sort6.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/sort8_i32.h

**Public symbol:** modulenta_sort8_i32

**Implementation unit:** src/modulenta_sort8_i32.c

**Signature:** `bool modulenta_sort8_i32(int32_t values[8]);`

**Purpose and contract:** Sort eight caller-provided int32_t values in place into nondecreasing order. A null array fails without accessing elements.

**Validation source:** tests/unit/test_sort8.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/span_overlap_u32.h

**Public symbol:** modulenta_span_overlap_u32

**Implementation unit:** src/modulenta_span_overlap_u32.c

**Signature:** `bool modulenta_span_overlap_u32(uint32_t a_start, uint32_t a_length, uint32_t b_start, uint32_t b_length);`

**Purpose and contract:** Test overlap of two valid half-open spans; empty/overflowing spans do not overlap.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/splitmix32_step.h

**Public symbol:** modulenta_splitmix32_step

**Implementation unit:** src/modulenta_splitmix32_step.c

**Purpose and contract:** Advance a 32-bit Weyl state and return its mixed output.

**Validation source:** `tests/unit/test_splitmix32_step.c` (independent fixed vectors for ordinary, wraparound, and maximum-state inputs), plus the aggregate direct-call test.

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/state_onehot_encode_u32.h

**Public symbol:** modulenta_state_onehot_encode_u32

**Implementation unit:** src/modulenta_state_onehot_encode_u32.c

**Signature:** `bool modulenta_state_onehot_encode_u32(uint8_t bit_index, uint32_t *onehot_value);`

**Purpose and contract:** Encode a bit index from 0 through 31 as a one-hot uint32 value.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/state_onehot_check_u32.h

**Public symbol:** modulenta_state_onehot_check_u32

**Implementation unit:** src/modulenta_state_onehot_check_u32.c

**Signature:** `bool modulenta_state_onehot_check_u32(uint32_t value);`

**Purpose and contract:** Return true iff exactly one bit is set; zero is not one-hot.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/state_onehot_index_u32.h

**Public symbol:** modulenta_state_onehot_index_u32

**Implementation unit:** src/modulenta_state_onehot_index_u32.c

**Signature:** `bool modulenta_state_onehot_index_u32(uint32_t onehot_value, uint8_t *bit_index);`

**Purpose and contract:** Return the index of the only set bit; reject zero and multi-bit values.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/stride_offset_u32.h

**Public symbol:** modulenta_stride_offset_u32

**Implementation unit:** src/modulenta_stride_offset_u32.c

**Signature:** `bool modulenta_stride_offset_u32(uint32_t index, uint32_t stride, uint32_t *offset);`

**Purpose and contract:** Compute index * stride as a uint32_t offset. A null output or multiplication overflow fails and preserves *offset; zero stride returns offset zero.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/table_nearest_index_i32.h

**Public symbol:** modulenta_table_nearest_index_i32

**Implementation unit:** src/modulenta_table_nearest_index_i32.c

**Signature:** `bool modulenta_table_nearest_index_i32(const int32_t *values, size_t count, int32_t query, size_t *index);`

**Purpose and contract:** Find the closest value in an arbitrary-order table. Equal distances select the lowest table index. Invalid arguments preserve *index.

**Validation source:** tests/unit/test_nearest.c


**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/table_validate_sorted_i32.h

**Public symbol:** modulenta_table_validate_sorted_i32

**Implementation unit:** src/modulenta_table_validate_sorted_i32.c

**Signature:** `bool modulenta_table_validate_sorted_i32(const int32_t *values, size_t count);`

**Purpose and contract:** Return true if values are nondecreasing; duplicates are allowed. An empty table is sorted and may use a null pointer.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/token_bucket_consume_u32.h

**Public symbol:** modulenta_token_bucket_consume_u32

**Implementation unit:** src/modulenta_token_bucket_consume_u32.c

**Signature:** `bool modulenta_token_bucket_consume_u32(uint32_t tokens, uint32_t requested, uint32_t *remaining_tokens);`

**Purpose and contract:** Consume requested tokens only when requested <= tokens. Insufficient tokens or a null output fails and preserves *remaining_tokens.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

## include/modulenta/utility/token_bucket_refill_u32.h

**Public symbol:** modulenta_token_bucket_refill_u32

**Implementation unit:** src/modulenta_token_bucket_refill_u32.c

**Signature:** `bool modulenta_token_bucket_refill_u32(uint32_t tokens, uint32_t elapsed_ticks, uint32_t tokens_per_tick, uint32_t capacity, uint32_t *updated_tokens);`

**Purpose and contract:** Add elapsed_ticks * tokens_per_tick up to capacity. Reject null output or tokens > capacity without writing; multiplication is guarded by remaining capacity and successful results never exceed capacity.

**Validation source:** tests/unit/test_all_public_api.c (direct boundary checks).

**Test coverage:** boundary and contract assertions are in `tests/unit/test_all_public_api.c`.

**Integration notes:** use the exact fixed-width types and units shown in the declaration; check the boolean/status return before consuming an output pointer; do not assume overlap, rounding or overflow behavior beyond the contract above.

