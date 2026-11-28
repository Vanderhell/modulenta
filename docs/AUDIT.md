# Technical audit

## Scope

The product exports 44 callable functions from 44 public C99 headers and 44 explicit implementation units. the product source uses the `modulenta_` / `MODULENTA_` namespace and `include/modulenta/utility/` header paths.

## Preservation and coverage

- Original public headers, source units, and 107 top-level C test files were archived under the internal PrimitiveCore research-artifact area before in-product archive removal. The archive contains 195 files verified against a SHA-256 manifest.
- Normalized public implementation-body comparison matched 44/44 APIs. No production algorithm body was changed.
- `tests/unit/test_all_public_api.c` directly calls all 44 public functions.
- The active gate contains 10 behavior tests, 44 isolated C header tests, and one combined C++ header/link smoke: 55 CTest tests.
- Five sort oracle tests use independent ordering references, fixed deterministic inputs and 200,000 generated values per operation.

## Findings

| Classification | Finding | Resolution |
|---|---|---|
| BUG (build integration) | The prior CMake source list used `GLOB`, exposed a generic include root, enabled tests by default, and did not provide an installable namespaced target. | Added explicit C99 source list, `Modulenta::Modulenta`, target-local strict warnings, opt-in tests/examples, install/export, package config, and direct-source integration support. |
| BUG (Release test execution) | Five sort oracle programs used `assert`; Release builds defined `NDEBUG`, which removed the checks. | Each sort test undefines `NDEBUG` before including `assert.h`; Release now executes their checks. |
| BUG (test portability) | Migrated sort tests relied on incidental inclusion for `NULL` and failed strict Linux compilation. | Added the required `<stddef.h>` includes. |
| BUG (Clang strict build) | Migrated C source files lacked final newline characters, triggering Clang's `-Wnewline-eof` under `-Werror`. | Added final newlines; strict Clang build passes. |
| OK (production algorithms) | The normalized migration comparison found all 44 public implementation bodies unchanged. | No production arithmetic changes were made. |
| RISK | Most APIs have direct boundary/contract tests but not separate randomized differential campaigns. | Documentation distinguishes direct API coverage from broader differential coverage; complete proof over all input domains is not claimed. |
| RISK | Historical ESP32-S3 performance data predates the API namespace migration. | Historical numbers remain labeled; current hardware and per-API measurements are tracked separately. |

## Validation status

Compiler, CTest, sanitizer, package integration, and current hardware results are recorded in [Testing](TESTING.md) and [Performance](PERFORMANCE.md). Test results are deterministic samples, not exhaustive correctness proofs.
