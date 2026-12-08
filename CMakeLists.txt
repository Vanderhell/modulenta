cmake_minimum_required(VERSION 3.16)
project(Modulenta VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(MODULENTA_BUILD_TESTS "Build Modulenta validation tests" OFF)
option(MODULENTA_BUILD_EXAMPLES "Build Modulenta examples" OFF)
option(MODULENTA_STRICT_WARNINGS "Treat supported compiler warnings as errors" ON)

function(modulenta_apply_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(MODULENTA_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(MODULENTA_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()

add_library(modulenta STATIC
    src/modulenta_accumulate_product_i32.c
    src/modulenta_accumulate_square_i32.c
    src/modulenta_adc_oversample_accumulate_u32.c
    src/modulenta_approx_uniform_knots_u32.c
    src/modulenta_arithmetic_sequence_sum_i32.c
    src/modulenta_binary_centroid_accum_i32.c
    src/modulenta_binary_majority3x3_u32.c
    src/modulenta_binary_run_horizontal_u32.c
    src/modulenta_binary_to_offset_i32.c
    src/modulenta_binary_width_u32.c
    src/modulenta_bswap64_u64.c
    src/modulenta_calibrate_piecewise_i32.c
    src/modulenta_cell_laplacian4_i32.c
    src/modulenta_cell_laplacian8_i32.c
    src/modulenta_counter_hysteretic_u32.c
    src/modulenta_decimal_digit_count_u64.c
    src/modulenta_lcg_jump_u32.c
    src/modulenta_lower_bound_i32.c
    src/modulenta_majority_decode3_u32.c
    src/modulenta_midpoint_u64_safe.c
    src/modulenta_monotonic_search_i32.c
    src/modulenta_nearest_sorted_i32.c
    src/modulenta_ntc_adc_from_resistance_u32.c
    src/modulenta_offset_to_binary_i32.c
    src/modulenta_opt_argmax_small_i32.c
    src/modulenta_opt_argmin_small_i32.c
    src/modulenta_round_robin_next_u32.c
    src/modulenta_sensor_disagreement_i32.c
    src/modulenta_signed_width_i32.c
    src/modulenta_sort3_i32.c
    src/modulenta_sort4_i32.c
    src/modulenta_sort5_i32.c
    src/modulenta_sort6_i32.c
    src/modulenta_sort8_i32.c
    src/modulenta_span_overlap_u32.c
    src/modulenta_splitmix32_step.c
    src/modulenta_state_onehot_encode_u32.c
    src/modulenta_state_onehot_check_u32.c
    src/modulenta_state_onehot_index_u32.c
    src/modulenta_stride_offset_u32.c
    src/modulenta_table_nearest_index_i32.c
    src/modulenta_table_validate_sorted_i32.c
    src/modulenta_token_bucket_consume_u32.c
    src/modulenta_token_bucket_refill_u32.c
)
add_library(Modulenta::Modulenta ALIAS modulenta)
set_target_properties(modulenta PROPERTIES
    EXPORT_NAME Modulenta
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO)
target_compile_features(modulenta PUBLIC c_std_99)
target_include_directories(modulenta PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
modulenta_apply_warnings(modulenta)

if(MODULENTA_BUILD_EXAMPLES)
    add_executable(modulenta_example_minimal examples/minimal.c)
    target_link_libraries(modulenta_example_minimal PRIVATE Modulenta::Modulenta)
    set_target_properties(modulenta_example_minimal PROPERTIES
        C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
    modulenta_apply_warnings(modulenta_example_minimal)
endif()

if(MODULENTA_BUILD_TESTS)
    enable_testing()
    enable_language(CXX)
    set(MODULENTA_BEHAVIOR_TESTS
        test_nearest
        test_binary_majority3x3_u32
        test_opt_argmax_small_i32
        test_opt_argmin_small_i32
        test_lower_bound_i32
        test_monotonic_search_i32
        test_binary_width_u32
        test_signed_width_i32
        test_decimal_digit_count_u64
        test_midpoint_u64_safe
        test_approx_uniform_knots_u32
        test_all_public_api
        test_splitmix32_step
        test_sort3
        test_sort4
        test_sort5
        test_sort6
        test_sort8)
    foreach(test_name IN LISTS MODULENTA_BEHAVIOR_TESTS)
        add_executable(modulenta_test_${test_name} tests/unit/${test_name}.c)
        target_link_libraries(modulenta_test_${test_name} PRIVATE Modulenta::Modulenta)
        set_target_properties(modulenta_test_${test_name} PROPERTIES
            C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        modulenta_apply_warnings(modulenta_test_${test_name})
        if(MSVC)
            target_compile_options(modulenta_test_${test_name} PRIVATE /UNDEBUG)
        else()
            target_compile_options(modulenta_test_${test_name} PRIVATE -UNDEBUG)
        endif()
        add_test(NAME modulenta.${test_name} COMMAND modulenta_test_${test_name})
    endforeach()

    set(MODULENTA_PUBLIC_HEADERS
        utility/accumulate_product_i32.h
        utility/accumulate_square_i32.h
        utility/adc_oversample_accumulate_u32.h
        utility/approx_uniform_knots_u32.h
        utility/arithmetic_sequence_sum_i32.h
        utility/binary_centroid_accum_i32.h
        utility/binary_majority3x3_u32.h
        utility/binary_run_horizontal_u32.h
        utility/binary_to_offset_i32.h
        utility/binary_width_u32.h
        utility/bswap64_u64.h
        utility/calibrate_piecewise_i32.h
        utility/cell_laplacian4_i32.h
        utility/cell_laplacian8_i32.h
        utility/counter_hysteretic_u32.h
        utility/decimal_digit_count_u64.h
        utility/lcg_jump_u32.h
        utility/lower_bound_i32.h
        utility/majority_decode3_u32.h
        utility/midpoint_u64_safe.h
        utility/monotonic_search_i32.h
        utility/nearest_sorted_i32.h
        utility/ntc_adc_from_resistance_u32.h
        utility/offset_to_binary_i32.h
        utility/opt_argmax_small_i32.h
        utility/opt_argmin_small_i32.h
        utility/round_robin_next_u32.h
        utility/sensor_disagreement_i32.h
        utility/signed_width_i32.h
        utility/sort3_i32.h
        utility/sort4_i32.h
        utility/sort5_i32.h
        utility/sort6_i32.h
        utility/sort8_i32.h
        utility/span_overlap_u32.h
        utility/splitmix32_step.h
        utility/state_onehot_encode_u32.h
        utility/state_onehot_check_u32.h
        utility/state_onehot_index_u32.h
        utility/stride_offset_u32.h
        utility/table_nearest_index_i32.h
        utility/table_validate_sorted_i32.h
        utility/token_bucket_consume_u32.h
        utility/token_bucket_refill_u32.h)
    foreach(header IN LISTS MODULENTA_PUBLIC_HEADERS)
        string(REPLACE "/" "_" header_test_name "${header}")
        string(REPLACE ".h" "" header_test_name "${header_test_name}")
        set(header_smoke_source "${CMAKE_CURRENT_BINARY_DIR}/header_${header_test_name}.c")
        file(WRITE "${header_smoke_source}"
            "#include <modulenta/${header}>\nint main(void) { return 0; }\n")
        add_executable(modulenta_header_${header_test_name} "${header_smoke_source}")
        target_link_libraries(modulenta_header_${header_test_name} PRIVATE Modulenta::Modulenta)
        set_target_properties(modulenta_header_${header_test_name} PROPERTIES
            C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        modulenta_apply_warnings(modulenta_header_${header_test_name})
        add_test(NAME modulenta.header.${header_test_name}
            COMMAND modulenta_header_${header_test_name})
    endforeach()

    set(MODULENTA_CPP_SMOKE "")
    foreach(header IN LISTS MODULENTA_PUBLIC_HEADERS)
        string(APPEND MODULENTA_CPP_SMOKE "#include <modulenta/${header}>\n")
    endforeach()
    string(APPEND MODULENTA_CPP_SMOKE "int main() { return 0; }\n")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp" "${MODULENTA_CPP_SMOKE}")
    add_executable(modulenta_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp")
    target_link_libraries(modulenta_headers_cpp PRIVATE Modulenta::Modulenta)
    modulenta_apply_warnings(modulenta_headers_cpp)
    add_test(NAME modulenta.headers_cpp COMMAND modulenta_headers_cpp)
endif()

install(TARGETS modulenta EXPORT ModulentaTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT ModulentaTargets FILE ModulentaTargets.cmake NAMESPACE Modulenta::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Modulenta)
configure_package_config_file(cmake/ModulentaConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/ModulentaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Modulenta)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/ModulentaConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/ModulentaConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/ModulentaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Modulenta)
