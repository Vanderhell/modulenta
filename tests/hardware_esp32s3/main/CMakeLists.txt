set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/unit/test_all_public_api.c"
"${ROOT}/tests/unit/test_approx_uniform_knots_u32.c"
"${ROOT}/tests/unit/test_binary_majority3x3_u32.c"
"${ROOT}/tests/unit/test_binary_width_u32.c"
"${ROOT}/tests/unit/test_decimal_digit_count_u64.c"
"${ROOT}/tests/unit/test_lower_bound_i32.c"
"${ROOT}/tests/unit/test_midpoint_u64_safe.c"
"${ROOT}/tests/unit/test_monotonic_search_i32.c"
"${ROOT}/tests/unit/test_nearest.c"
"${ROOT}/tests/unit/test_opt_argmax_small_i32.c"
"${ROOT}/tests/unit/test_opt_argmin_small_i32.c"
"${ROOT}/tests/unit/test_signed_width_i32.c"
"${ROOT}/tests/unit/test_sort3.c"
"${ROOT}/tests/unit/test_sort4.c"
"${ROOT}/tests/unit/test_sort5.c"
"${ROOT}/tests/unit/test_sort6.c"
"${ROOT}/tests/unit/test_sort8.c"
"${ROOT}/tests/unit/test_splitmix32_step.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/modulenta_accumulate_product_i32.c"
"${ROOT}/src/modulenta_accumulate_square_i32.c"
"${ROOT}/src/modulenta_adc_oversample_accumulate_u32.c"
"${ROOT}/src/modulenta_approx_uniform_knots_u32.c"
"${ROOT}/src/modulenta_arithmetic_sequence_sum_i32.c"
"${ROOT}/src/modulenta_binary_centroid_accum_i32.c"
"${ROOT}/src/modulenta_binary_majority3x3_u32.c"
"${ROOT}/src/modulenta_binary_run_horizontal_u32.c"
"${ROOT}/src/modulenta_binary_to_offset_i32.c"
"${ROOT}/src/modulenta_binary_width_u32.c"
"${ROOT}/src/modulenta_bswap64_u64.c"
"${ROOT}/src/modulenta_calibrate_piecewise_i32.c"
"${ROOT}/src/modulenta_cell_laplacian4_i32.c"
"${ROOT}/src/modulenta_cell_laplacian8_i32.c"
"${ROOT}/src/modulenta_counter_hysteretic_u32.c"
"${ROOT}/src/modulenta_decimal_digit_count_u64.c"
"${ROOT}/src/modulenta_lcg_jump_u32.c"
"${ROOT}/src/modulenta_lower_bound_i32.c"
"${ROOT}/src/modulenta_majority_decode3_u32.c"
"${ROOT}/src/modulenta_midpoint_u64_safe.c"
"${ROOT}/src/modulenta_monotonic_search_i32.c"
"${ROOT}/src/modulenta_nearest_sorted_i32.c"
"${ROOT}/src/modulenta_ntc_adc_from_resistance_u32.c"
"${ROOT}/src/modulenta_offset_to_binary_i32.c"
"${ROOT}/src/modulenta_opt_argmax_small_i32.c"
"${ROOT}/src/modulenta_opt_argmin_small_i32.c"
"${ROOT}/src/modulenta_round_robin_next_u32.c"
"${ROOT}/src/modulenta_sensor_disagreement_i32.c"
"${ROOT}/src/modulenta_signed_width_i32.c"
"${ROOT}/src/modulenta_sort3_i32.c"
"${ROOT}/src/modulenta_sort4_i32.c"
"${ROOT}/src/modulenta_sort5_i32.c"
"${ROOT}/src/modulenta_sort6_i32.c"
"${ROOT}/src/modulenta_sort8_i32.c"
"${ROOT}/src/modulenta_span_overlap_u32.c"
"${ROOT}/src/modulenta_splitmix32_step.c"
"${ROOT}/src/modulenta_state_onehot_encode_u32.c"
"${ROOT}/src/modulenta_state_onehot_check_u32.c"
"${ROOT}/src/modulenta_state_onehot_index_u32.c"
"${ROOT}/src/modulenta_stride_offset_u32.c"
"${ROOT}/src/modulenta_table_nearest_index_i32.c"
"${ROOT}/src/modulenta_table_validate_sorted_i32.c"
"${ROOT}/src/modulenta_token_bucket_consume_u32.c"
"${ROOT}/src/modulenta_token_bucket_refill_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/unit/test_all_public_api.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/unit/test_approx_uniform_knots_u32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/unit/test_binary_majority3x3_u32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/unit/test_binary_width_u32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/unit/test_decimal_digit_count_u64.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/unit/test_lower_bound_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/unit/test_midpoint_u64_safe.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/unit/test_monotonic_search_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/unit/test_nearest.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/unit/test_opt_argmax_small_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/unit/test_opt_argmin_small_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/unit/test_signed_width_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/unit/test_sort3.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/unit/test_sort4.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/unit/test_sort5.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/unit/test_sort6.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/unit/test_sort8.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/unit/test_splitmix32_step.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
