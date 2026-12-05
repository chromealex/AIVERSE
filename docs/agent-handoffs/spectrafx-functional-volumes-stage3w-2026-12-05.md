# Stage 3W — native scene functional scheduler

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture/preview head: a9b5d8d278d16549d2e8eba54ea726392f285e04.
New engine/fx/SpectraFunctionalSceneScheduler.h, tests/spectrafx_functional_scene_scheduler_test.h,
examples/spectrafx/functional_scene_scheduler_preview.cpp; updated
SpectraSceneVolumeWorld.h, SpectraGpuVolumeRenderer.h, ClientFx.h/.cpp,
StudioSpectraSources.h, existing functional fixture, skill, manifest
and roadmap.

Native registry up to 256 assets and visible snapshots up to 4096
sources. Identity/effect/revision age, translation/uniform scale,
explicit native register/unregister; failed snapshots fail closed.
Cached bounds grouped by 32-unit world cells; visible-priority ranking
by coverage, size, priority and distance. Each camera ranks candidates;
no occlusion proof, sublinear complexity or fairness guarantee.
8/128/64 batch caps, deferred sources retained and age but do not
contribute to optical/shadow fields of that camera. Stateless screen
LOD and shared sample cap, optional timing feedback with explicit
batchMinPrimarySteps floor. Existing shared HDR renderer, no GPU ABI
growth. Client/Studio existing visible SpectraSource route recognizes
registered names; graph overrides unsupported. Existing flat-map and
client Medium+ gate. Native registration required; no asset JSON,
graph/inspector authoring or LENS callbacks. Gas separate composition
remains approximate; stats last composed camera. Host manages timing key.

Exact local scheduler c25f55c0, test 85ca01c8, preview e035c101,
Batch/BatchTiles/ScreenQuality/GpuData/Field/preset Git hashes checked.
C++17 -O3 strict warnings with prior minimal math/volume-helper subset.
64 new and 301170 batch/tile assertions PASS. 4096-source diagnostic
64 cells, each camera 25 visible-priority candidates, 8 admitted,
4088 deferred, 104 parts and 8 masks, LOD2.5, 64 primary/2 shadow;
two disjoint selected sets at t2.1. Cold CPU plan 8.159 ms, mean
50 cached camera plans .311 ms; excludes snapshot sync and rendering.
Two 144x96 CPU BatchField captures and source map from actual CSV.
Native fixture registered, not executed. Full engine CMake/CTest,
client/Studio compile, shaders/device rendering, LENS, GPU timing,
GLES/A05s and skill catalog NOT RUN. No merge/publish.
Next: functional asset codec, graph/editor controls, native acceptance,
larger scene batching/admission fairness and measured mobile performance.
