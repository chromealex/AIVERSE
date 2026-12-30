# Large heat and ground fields on ARM64

Implementation 866aa73fc2, based on 0f3971b0c0. The whole-engine reading before this change was 31.3% switched and 58.1% written.

## What changed

The earlier measurements in fledge-sim-matter.md used Linux x64. On macOS ARM64, ground and the complete thermal tick were already faster than the original CPU implementation. Isolated heat conduction still cost about 40% more. This stage changes engine/fledge/heat.fdg only in the simulation. The soft ground solver needed no change.

The heat pass now classifies occupied spans independently of the air at their ends. Adjacent rows with identical material bytes share the span description. Energy, temperature, wind and phase still belong to each cell. Empty rows only need air if they touch an occupied row. Mixed rows still prepare gaps. Only matter touching a boundary needs the exterior value there. Each exchange uses the original integer law, including its rounding towards zero. A trial fusing the three pairs into one loop had similar ARM64 timing. Keeping the original paired loops preserves the form previously vectorized by GCC.

## Measurement

Compiled the original HeatField and SoftGround sources and their SIMD headers from 206790506c, the parent of 8b8b9e2d8f. Used the unmodified C++ defaults with automatic SIMD. The two Fledge builds used the pinned compiler, locked dependencies and the heat and ground exports of engine/fledge/exports/sim.fdg in a temporary library. Used fledge build --release --lib static --emit-c with the loop, size and inline transformations from tools/fledge/generate.py. Compiled both libraries and the original code with Apple Clang for ARM64, -O3 -DNDEBUG -ffp-contract=off -fno-fast-math. All temporary work was on the designated build volume.

The heat workload used the ice and iron boxes from tests/fledge/heat.cpp, 96 × 32 × 96, for 30 calls per fresh field. The sand workload used the 40 heaps from tests/fledge/soft_ground.cpp, 512 × 512, for 60 steps. The table gives milliseconds per call. Each of three runs measured seven timed batches after a warmup. These are medians of the three run medians. Process order varied. Construction and final checksums were outside the timed interval.

| Operation | Original C++ | Fledge before | Fledge after | Final checksum |
| --- | ---: | ---: | ---: | --- |
| Conduct | 0.2832 | 0.3971 | 0.2747 | ac7be7b4045ab1f3 |
| Settle | 0.7634 | 0.4866 | 0.4848 | 4a6c3fe659652c83 |
| Heat step | 1.0599 | 0.8953 | 0.7653 | ac7be7b4045ab1f3 |
| Sand step | 0.3844 | 0.3333 | 0.3366 | 173b5b6a09533663 |

All checksums agreed across runs. The small variation on the unchanged sand code gives an indication of timing noise. Other work shared the machine and the build volume stalled during staging. Reusing the earlier staged source links on the same volume completed the tests. These measurements establish parity for the sampled ARM64 workloads only.

## Checks and integration

tests/fledge/modules/heat_conduction_test.fdg reproduces the large heat checksum and six further results from an independent probe of 206790506c. Cases include axes one cell thick, rows with holes and differing neighbours, six or sixteen passes, local sources at both extremes, warm and insulated floors and nonzero scratch arrays. With heat_field_test and ground_field_test the pinned fledge test passed 8/8 fixed and 8/8 float, including all previous material and save references.

No GPU, x86 or WebAssembly run in this stage. No C++ caller, generated file or source was removed. Regenerate the normal export bundle at integration and recheck other CPU architectures on their own machines.
