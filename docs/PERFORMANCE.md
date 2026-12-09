# Performance

## ESP32-S3 validation run (2026-12-08)

The ESP32-S3 validation firmware executed all 18 enabled Modulenta test programs successfully at 240 MHz, built with ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The complete validation firmware binary was 214,128 bytes and includes ESP-IDF runtime and test harness.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **4269 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `44` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `modulenta_accumulate_product_i32` | 3 | 434 | 36 | 1204 |
| `modulenta_accumulate_square_i32` | 2 | 425 | 57 | 794 |
| `modulenta_adc_oversample_accumulate_u32` | 2 | 210 | 39 | 382 |
| `modulenta_approx_uniform_knots_u32` | 108134 | 1357 | 46 | 4188 |
| `modulenta_arithmetic_sequence_sum_i32` | 3 | 426 | 44 | 1181 |
| `modulenta_binary_centroid_accum_i32` | 100003 | 87 | 38 | 1818 |
| `modulenta_binary_majority3x3_u32` | 517 | 90 | 35 | 585 |
| `modulenta_binary_run_horizontal_u32` | 100005 | 146 | 44 | 1706 |
| `modulenta_binary_to_offset_i32` | 2 | 283 | 45 | 521 |
| `modulenta_binary_width_u32` | 100068 | 38 | 38 | 280 |
| `modulenta_bswap64_u64` | 1 | 451 | 451 | 451 |
| `modulenta_calibrate_piecewise_i32` | 3 | 1744 | 50 | 5107 |
| `modulenta_cell_laplacian4_i32` | 2 | 96 | 32 | 160 |
| `modulenta_cell_laplacian8_i32` | 2 | 34 | 32 | 37 |
| `modulenta_counter_hysteretic_u32` | 4 | 349 | 65 | 1198 |
| `modulenta_decimal_digit_count_u64` | 100042 | 647 | 38 | 2142 |
| `modulenta_lcg_jump_u32` | 2 | 391 | 333 | 450 |
| `modulenta_lower_bound_i32` | 178388 | 117 | 37 | 1540 |
| `modulenta_majority_decode3_u32` | 1 | 34 | 34 | 34 |
| `modulenta_midpoint_u64_safe` | 100050 | 32 | 32 | 73 |
| `modulenta_monotonic_search_i32` | 100053 | 1196 | 42 | 2970 |
| `modulenta_nearest_sorted_i32` | 50002 | 503 | 46 | 3703 |
| `modulenta_ntc_adc_from_resistance_u32` | 100005 | 471 | 44 | 1965 |
| `modulenta_offset_to_binary_i32` | 2 | 392 | 40 | 744 |
| `modulenta_opt_argmax_small_i32` | 19538 | 91 | 44 | 1843 |
| `modulenta_opt_argmin_small_i32` | 19538 | 91 | 44 | 1537 |
| `modulenta_round_robin_next_u32` | 2 | 295 | 48 | 542 |
| `modulenta_sensor_disagreement_i32` | 1 | 451 | 451 | 451 |
| `modulenta_signed_width_i32` | 100099 | 42 | 38 | 1501 |
| `modulenta_sort3_i32` | 2346692 | 612 | 611 | 2089 |
| `modulenta_sort4_i32` | 394484 | 998 | 499 | 3026 |
| `modulenta_sort5_i32` | 571296 | 1769 | 35 | 5380 |
| `modulenta_sort6_i32` | 731444 | 100 | 35 | 2305 |
| `modulenta_sort8_i32` | 590628 | 237 | 36 | 3152 |
| `modulenta_span_overlap_u32` | 2 | 285 | 40 | 530 |
| `modulenta_splitmix32_step` | 5 | 572 | 238 | 1207 |
| `modulenta_state_onehot_check_u32` | 35 | 44 | 39 | 236 |
| `modulenta_state_onehot_encode_u32` | 36 | 51 | 40 | 346 |
| `modulenta_state_onehot_index_u32` | 36 | 157 | 44 | 934 |
| `modulenta_stride_offset_u32` | 2 | 340 | 41 | 640 |
| `modulenta_table_nearest_index_i32` | 365684 | 5986 | 42 | 27507 |
| `modulenta_table_validate_sorted_i32` | 3 | 202 | 40 | 520 |
| `modulenta_token_bucket_consume_u32` | 2 | 147 | 37 | 257 |
| `modulenta_token_bucket_refill_u32` | 1 | 791 | 791 | 791 |
