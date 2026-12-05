# Stage 3Z — feature closure source

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: dddbf2f4003f1297ae6e190640a540bd717503ee.
Updated SpectraFunctionalGraph, SpectraVolumeGraph, SpectraAuthoring,
SpectraFunctionalSceneScheduler, SpectraGpuVolumeRenderer,
SpectraSceneVolumeWorld, ClientFx, GameClient, CameraPostFxPool,
StudioSpectraSources, StudioSpectraPreview, SpectraGraphOps; Studio web
functional model/inspector/canvas/native preview/types; new
SpectraFunctionalGizmo.tsx, mixed presentation test header, existing
asset/model tests and fixture; skill, manifest and roadmap.

Independent functional/gas/particle Graph v2 branches. Functional output
has no direct execution/data links. Add branches and validate full
presentation on inspector apply. Existing runtime compilers and
simulation ownership preserved. Colocated gas/analytic uses existing
Hybrid renderer, unity weights, no thermal gate/backtrace, shared gas
material, age on successful gas ticks, placed definition follows gas
attachment mode. Separate sources and particle outputs remain distinct.
Native Studio preserveTime reload only if remaining graph and GPU
options equal; opt-in debounced live apply, local 3D axis guide (not
native viewport overlay). Managed unrestricted LENS HDR contribution,
primary + four secondary view renderers, existing fence retirement.
No extra simulation ticks. Secondary depth-aware particles/restricted
visibility not included. Existing 8/128/64 batch caps unchanged.

Verification: exact graph helper d3883ff1, TS model 5f1d6472, C++ test
9dd65f8b, TS test 82154bb9, Json.cpp 0b1ccb5b checked. C++20 standalone
minimal dependencies -O3 strict warnings with linker GC:
1262522 assertions PASS, including 11 new mixed split/append/edit
assertions. Strict standalone TS noEmit, six Node22 tests PASS.
CPU mask gizmo edit center X .48->.03 and radius X .5->.35,
128x128 t2.1, 1677 display pixels changed. Existing exact-model
and prior asset_preview binary, not native GPU capture.
New full-engine mixed presentation and view-owner fixture registered,
not executed. Full checkout unavailable in container (GitHub DNS
failure); full engine CMake/CTest, React/Vite, native Studio/client,
LENS, shader compile, GPU execution, A05s, catalog/package NOT RUN.
No merge/publish. Do not mark production complete. Hold further
expansion for native acceptance and fix only discovered failures;
native viewport overlay, secondary depth-aware particles/restricted
audiences and cross-domain links remain outside this delivery.
