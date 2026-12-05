# Stage 3V — screen-space batch tile masks

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture/preview head: 82bf7b14bcaafae0fe1e22845d60bd89f739e1f6.
New engine/fx/SpectraFunctionalBatchTiles.h, tests/spectrafx_functional_batch_tiles_test.h,
examples/spectrafx/functional_batch_tiles_preview.cpp; updated Batch,
FunctionalRenderShaders, VolumeRenderShaders, GpuVolumeRenderer,
existing fixture, skill, manifest and roadmap.

Optional 16x16 normalized screen grid; 8-bit active source mask per tile.
Projected padded AABBs, uncertainty full-mask fallback, inverse residual
admission. Header row0.w table offset; 1024 additional bytes per batch
slot (21536 total, three slots 64608). No new binding. Primary-only mask,
full shadow/receiver field, early-out after receiver shadows, unchanged
nonempty ray-bin schedule. Full-screen dispatch still runs.
Existing screen policy selects stateless independent source LODs, shared
step/shadow cap max of selected requests, optional timing cap. Author
level cap, explicit filter flag; no per-source history. Reject shared
screen state/global filter/spatial index on batch. Existing batch caps.
CPU BatchField compacted source indices and masked primary oracle.

Exact local Batch 277411ae, BatchTiles 4516be97, ScreenQuality c2ad692a,
test e3c1921c, preview b9974eb6, existing GpuData a3a1b8ac,
Field e7c8e84c and preset 6e5dc776 hashes. C++17 -O3 strict warnings
with minimal math/volume-helper subset. 256562 new + 44608 previous
batch assertions PASS. Native fixture registered not run.
CPU preview 6 sources/78 parts, 144x96, LOD2.5, 96 primary/2 shadow,
197/256 occupied tiles, 3186/13824 empty pixels. Primary steps
1327104/1021248, source visits 7962624/2192832. Zero integral mismatches;
display bytes exact. Diagnostic counts not GPU timing or FPS.
Full checkout/engine CMake/CTest, shader compile, actual GPU, scene/Studio,
GLES/A05s, catalog NOT RUN. No merge/publish or photorealistic acceptance.
Next: native shader acceptance, scene entity admission and actual GPU
timing, per-source quality history and measured tile dispatch.
