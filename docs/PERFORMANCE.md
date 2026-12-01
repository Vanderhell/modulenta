# Performance

## Historical aggregate measurement

An ESP32-S3 v0.2 workload at 240 MHz called the boundary suite for all 44 public operations 1,000 times. It recorded 9,225,240 cycle-counter ticks total, or an integer average of 9,225 ticks per full suite iteration. The figure includes test control flow and may include interrupt/runtime effects; it is not a per-API cycle cost or a proven worst-case timing bound. This is historical evidence from an earlier source revision.

An Arduino ESP32 3.3.10 build for the Ozobot DRVKit profile reported 300,405 bytes of whole-sketch program storage and 21,756 bytes of global variables against a configured 327,680-byte internal RAM limit. These totals include framework/runtime and test-harness code; they are not isolated Modulenta flash or RAM contributions. The old measurement did not record per-API timings, isolated library size, compiler flags, compiler version, or stack high-water usage.

This evidence is historical and applies to the earlier source/API namespace. It must not be treated as a measurement of the current `modulenta_` revision.

## Current revision

- Current per-API cycles: **NOT MEASURED**.
- Current isolated library flash contribution: **NOT MEASURED**.
- Current static RAM contribution: **NOT MEASURED**.
- Current stack use: **NOT MEASURED**.
- No algorithm optimization or before/after comparison was performed.
- Current hardware verification state is recorded in [Testing](TESTING.md).
