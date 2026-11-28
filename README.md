# Modulenta

![CI](https://github.com/Vanderhell/modulenta/actions/workflows/ci.yml/badge.svg) ![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg) ![Language](https://img.shields.io/badge/language-C99-informational.svg)

![Modulenta banner](docs/banner.svg)

Modulenta is a compact C99 library of bounded integer utilities for embedded applications. It provides small, independently linkable operations for ordering, indexing, bit representations, binary images, sensor values, state tracking, and token-bucket rate limits.

## Typical uses

- Sort and search small caller-owned tables without heap allocation.
- Convert packed or offset-binary measurements and compute bounded indices.
- Accumulate sensor readings and calibrate piecewise sensor curves.
- Analyze compact binary neighborhoods, centroids, and local differences.
- Track one-hot states, deterministic PRNG state, and token buckets.

## Public API groups

| Area | Examples |
|---|---|
| Small-array ordering and search | `modulenta_sort*_i32`, `modulenta_lower_bound_i32`, `modulenta_table_nearest_index_i32` |
| Integer representation and bounds | `modulenta_binary_width_u32`, `modulenta_signed_width_i32`, `modulenta_offset_to_binary_i32`, `modulenta_stride_offset_u32` |
| Binary image and grid utilities | `modulenta_binary_majority3x3_u32`, `modulenta_binary_centroid_accum_i32`, `modulenta_cell_laplacian4_i32` |
| Sensor and calibration | `modulenta_adc_oversample_accumulate_u32`, `modulenta_calibrate_piecewise_i32`, `modulenta_ntc_adc_from_resistance_u32` |
| State and rate control | `modulenta_state_onehot_encode_u32`, `modulenta_counter_hysteretic_u32`, `modulenta_token_bucket_refill_u32` |

The complete input, output, overflow, rounding, and failure contracts are listed in [API Reference](docs/API_REFERENCE.md).

## Engineering properties

- C99 implementation with fixed-width integer interfaces.
- Deterministic arithmetic and caller-owned state and buffers.
- No required heap, operating system, threads, or third-party runtime.
- Explicit production source list and selective translation-unit integration.
- Public headers support C and C++ inclusion.

## Quick start

```c
#include <modulenta/utility/binary_width_u32.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const uint32_t sample = UINT32_C(12345);
    const uint8_t bits = modulenta_binary_width_u32(sample);
    printf("%u significant bits\n", (unsigned)bits);
    return bits == 14u ? 0 : 1;
}
```

### CMake dependency

```cmake
find_package(Modulenta 0.2 CONFIG REQUIRED)
target_link_libraries(firmware PRIVATE Modulenta::Modulenta)
```

Use `add_subdirectory(path/to/modulenta)` to build from a source checkout. Tests and examples are disabled by default for consumers.

### Direct source integration

Include the required header from `include/modulenta/utility/` and compile only its matching source file. For the example above, add `src/modulenta_binary_width_u32.c` and use `include/` as the header root.

## Validation

All 44 callable functions have direct checks in `tests/unit/test_all_public_api.c`; focused independent suites also cover small-array searches, fixed-domain argmin/argmax, the 3×3 binary majority operation, and sort3/4/5/6/8. CMake registers each behavior executable, each public-header smoke test, and a combined C++ header check. Exact compiler, sanitizer, hardware, and measurement status is maintained in [Testing](docs/TESTING.md) and [Performance](docs/PERFORMANCE.md).

Historical ESP32-S3 measurements apply to an earlier source revision. Current-revision hardware evidence is reported separately and is not inferred from historical results.

## License

Apache License 2.0, copyright Vanderhell. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
