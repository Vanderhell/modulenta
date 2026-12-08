# Performance

## ESP32-S3 validation run (2026-12-08)

The ESP32-S3 validation firmware executed all 18 enabled Modulenta test programs successfully at 240 MHz, built with ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

This test harness does not measure per-API cycles or isolated library footprint. Per-API cycles, library-only flash and static RAM, and stack usage are **not measured**. The complete validation firmware binary was 214,128 bytes and includes ESP-IDF runtime and test harness.
