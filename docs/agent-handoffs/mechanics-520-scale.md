# Workshop action scaling for 5.2.0

## Plan from 6693d65b73

Extend the existing mechanics520_bench CTest with 1, 8 and 32 sets of six placed entities on a constant grid. Leave all owners installed. Compare an idle world at each size with one native skill group at a time. Verify effects on each source and target through GameCore, access audit and repeated checksums. Measure actual step latency and ordinary C++ allocation traffic in separate runs. Use the same 20 Hz replay, report the full 50 ms tick interval for context and keep budgets without agreed thresholds open. This test adds no engine API, input path, simulation owner or runtime kernel.

These checks cover the CPU action workload. The adapter exemptions and GPU parity fixtures for POLARIS, RESONANCE and UMBRA are documented in [compute-gpu](../compute-gpu.md). GPU shader accuracy does not establish a performance budget.
