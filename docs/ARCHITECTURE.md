# Architecture

Modulenta is delivered as a C99 static library with one explicit C implementation unit per public operation. Public headers are grouped beneath `include/modulenta/utility/`; corresponding production code lives in `src/`. Private implementation support stays outside the public include tree.

The `Modulenta::Modulenta` CMake target owns its include paths and warning flags. Tests and examples are opt-in. Installation exports a namespaced target for `find_package()` consumers; `add_subdirectory()` and direct source compilation are also supported.

There is no required allocator, operating-system service, thread facility, or external runtime library. Functions use caller-owned buffers and state. Functions that can fail report status and follow the output-preservation contract in their public headers.
