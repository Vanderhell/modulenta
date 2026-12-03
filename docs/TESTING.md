# Testing and validation

## Current test gate

The CMake gate registers 61 tests:

- 16 behavior programs, including the direct 44-API contract suite, deterministic nearest-search differential tests, 100,000-case width/digit-count references, small-domain argmin/argmax checks, exhaustive binary-majority masks, and dedicated sort3/4/5/6/8 oracles.
- 44 C99 translation units that include each public header independently.
- One C++ translation unit that includes all public headers and links the C library.

`tests/unit/test_all_public_api.c` directly invokes every one of the 44 public functions with representative boundary, invalid-argument, and output-preservation checks. The focused sort tests use independent ordering references and 200,000 deterministic values for each supported sort length. Release assertions are explicitly re-enabled in assertion-based test programs; the aggregate API suite uses explicit checks.

These are strong deterministic checks, but they do not exhaust all domains or provide independent differential coverage for every operation.

The dedicated `test_binary_width_u32`, `test_signed_width_i32`, and
`test_decimal_digit_count_u64` programs each run 100,000 fixed-seed cases
against threshold/division reference calculations and check their boundary
values. MSVC 19.42.34444.0 strict Debug and Release full builds and CTest each
passed 61/61 on 2026-12-03. This is the current full-suite evidence for those
two configurations.

## Local host matrix

All listed configurations use strict warnings and ISO C99 with extensions disabled.

| Toolchain | Configuration | Result |
|---|---|---|
| GCC 16.1.0, WinLibs UCRT | Debug | PASS, 55/55 |
| GCC 16.1.0, WinLibs UCRT | Release | PASS, 55/55 |
| GCC 13.3.0, Ubuntu 24.04 / WSL | Debug | PASS, 55/55 |
| GCC 13.3.0, Ubuntu 24.04 / WSL | Release | PASS, 55/55 |
| Clang 18.1.3, Ubuntu 24.04 / WSL | Debug | PASS, 55/55 |
| Clang 18.1.3, Ubuntu 24.04 / WSL | Release | PASS, 55/55 |
| ClangCL 19.1.5, Visual Studio toolset | Debug | PASS, 55/55 |
| ClangCL 19.1.5, Visual Studio toolset | Release | PASS, 55/55 |
| MSVC 19.42.34444 | Debug | PASS, 61/61 (2026-12-03) |
| MSVC 19.42.34444 | Release | PASS, 61/61 (2026-12-03) |
| GCC 13.3.0 AddressSanitizer, Ubuntu 24.04 / WSL | Debug | PASS, 55/55 |
| GCC 13.3.0 UndefinedBehaviorSanitizer, Ubuntu 24.04 / WSL | Debug | PASS, 55/55 |
| GitHub Actions, commit `8075261a172032f112374f88b115eba07d237d84` | - | Historical PASS, 8/8 jobs in [run 46089799331](https://github.com/Vanderhell/modulenta/actions/runs/46089799331); predates the 61-test suite |

The compiler warning policy is `-Wall -Wextra -Wpedantic -Werror` for GCC/Clang and `/W4 /WX` for MSVC/ClangCL. The library sources and tests compile as C99; only the aggregate header/link smoke is C++.

The recorded 55/55 GCC, Clang, sanitizer and earlier CI results refer to the
pre-expansion suite. They have not been rerun against the current 61-test
configuration in this continuation; current full-suite results are MSVC
Debug and Release 61/61 above. No new Actions run was requested or started.

## Reproduce

```sh
cmake -S . -B build \
  -DMODULENTA_BUILD_TESTS=ON \
  -DMODULENTA_BUILD_EXAMPLES=ON \
  -DMODULENTA_STRICT_WARNINGS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The library can be consumed without tests or examples; both options default to OFF.

## Integration checks

PASS: the installed package was found with `find_package(Modulenta 0.2 CONFIG REQUIRED)` and linked through `Modulenta::Modulenta`; a separate `add_subdirectory()` C99 consumer built with zero tests registered by default; direct compilation of `src/modulenta_binary_width_u32.c` built and ran. Each consumer verified `modulenta_binary_width_u32(12345) == 14`. The optional minimal example also built and ran successfully.

## Hardware evidence

Historical ESP32-S3 evidence records a v0.2 run at 240 MHz and 44 successful API calls. It is not a current-source hardware result. The test and timing scope is retained in [Performance](PERFORMANCE.md).

Current revision: **HW NOT VERIFIED**. A read-only serial inventory during this run found no connected ESP32-S3 test device, so no firmware was flashed or executed. Do not interpret historical board evidence as current source verification.

## Historical CI record

An earlier five-executable CI configuration passed at commit `e70cd05` ([workflow run](https://github.com/Vanderhell/modulenta/actions/runs/42908355357)). This result predates the current CMake and test configuration.
