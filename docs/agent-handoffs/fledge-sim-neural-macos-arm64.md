# SYNAPSE CPU checksums on macOS arm64

2026-12-29. Tests `68f8f7e9d6`, base `23669bd1b9`. The branch measurement from `python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written. This stage changes tests only.

## Independent C++ reference

On macOS arm64 the existing `engine/fledge/neural_session.fdg` test reported
`16914583130372608406` against `11632427520900447396`. The pre-port C++ CPU inference on the same host also gave
`16914583130372608406`. The C++ comparison uses Apple clang 21.0.0, C++20, `-O0 -fno-fast-math -ffp-contract=off`,
matching the engine's floating-point options. The Fledge compiler was 1.0.0 (`daf7494932`). The underlying source of
the difference across hosts was not isolated to one math function. No change was made to inference, feature selection or floating-point options.

Use a separate scratch directory on the build volume. The old neural, compute, graphics and spatial headers must come from the same
revision. Early attempts with mixed revisions failed to locate headers and to link GPU timing methods. The final reference compiled
without any current engine include path. The current fixtures have no diff against the chosen C++ revision.

```sh
rev=2b2a783bbe1dddbbbcb6da60a80880f224a878a4
d=$(mktemp -d "$BUILD_ROOT/neural-check.XXXXXX")
export TMPDIR="$d" CLANG_MODULE_CACHE_PATH="$d/clang"
git archive "$rev" engine/neural engine/compute engine/core/WorkerPool.h engine/core/simd/StrictFp.h \
  engine/gfx/{BufferTextureCopy,Gfx,GpuTimingRouter,GpuAllocationBudget,GpuBackgroundWorkBudget,GpuPresentationWorkBudget,MetalShaderSource}.h \
  engine/spatial/{SpatialPredicates,GpuComputeKernel,GpuQuery,GpuQueryTypes}.h | tar -xf - -C "$d"
clang++ -std=c++20 -O0 -pipe -fno-fast-math -ffp-contract=off -I"$d" \
  tests/fledge/compare/old_sums/neural_session.cpp "$d"/engine/neural/{NeuralSession,OnnxReader}.cpp -o "$d/old"
"$d/old"
(cd engine/fledge && "$FLEDGE" test neural_session.fdg)
```

A temporary copy of the pre-change Fledge test printed the name and running sum after each fixture. A line-by-line diff against
`tests/fledge/compare/old_sums/neural_session.cpp` was empty. These values include all preceding cases. The matrix has four
option sets per network and five inputs per set, 340 runs in total.

| ONNX fixture | C++ and Fledge cumulative checksum |
| --- | ---: |
| `attention_block` | `1520287916488570532` |
| `cnn_pose` | `4695575386760800189` |
| `conv1d_vocoder` | `12395105814526639694` |
| `dyn_len_a` | `14460959899215537790` |
| `dyn_len_b` | `13971471562774382512` |
| `humanoid_locomotion` | `14458553979132806425` |
| `image_ops` | `13975309182288453207` |
| `legacy_fp16` | `4285080731821767676` |
| `mlp_policy` | `5529066763308810749` |
| `quant_policy` | `18291096334883386256` |
| `recurrent` | `11569601602329157510` |
| `reduce_pointwise` | `1299267683171175181` |
| `scatter_scan` | `12594434847579639815` |
| `seek_policy` | `16466727710297354203` |
| `seek_policy_q` | `6739953219441652943` |
| `stft_atan` | `1561887526368682367` |
| `upscale_x2` | `16914583130372608406` |

## Selection and validation

The dedicated test for `target.os=="macos"&&target.arch=="arm64"` checks every value above in order.
Other targets retain the original aggregate assertion. `fledge test --list` selected the new test on macOS arm64 only
and the original test on macOS x86_64, Linux arm64 and x86_64, iOS arm64 and Windows arm64.
These were checks of compile-time selection. Native execution was on macOS arm64 only.

- `fledge fmt --check neural_session.fdg` passed. Native `fledge test neural_session.fdg` passed 21/21, including with `--feature float`.
- Importers passed on the same host. Counts including imported tests were 24 for `neural_filter`, 34 for `neural_policy`, 26 for `neural_voice`,
  27 for `neural_voices`, 57 for `motion_net`, 83 for `motion_trial`, 51 for `capture_net_eye` and 53 for `capture_live`.
- `capture_rig` and `capture_gpu` each still failed the separate assertion in `capture_rig.fdg` at line 217. No rig reference changed here.
  The existing precision warnings in `neural_onnx` and `neural_plan` remain. No GPU or full native build was run in this stage.

Next, compare the rig result with its original C++ on the same host. Keep other architecture references unchanged without independent measurements.
