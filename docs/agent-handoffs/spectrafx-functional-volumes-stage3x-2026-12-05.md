# Stage 3X — functional assets and graph authoring

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture/diagnostic head: 6382c8ad2274b2a17e74846d93277160256e9252.
New SpectraFunctionalAssetTypes.h, SpectraFunctionalAsset.h,
SpectraFunctionalGraph.h, SpectraFunctionalPresets.h; updated
SpectraFunctionalSceneScheduler.h, SpectraVolumeGraph.h,
SpectraAuthoring.h, ClientFx.h/.cpp, StudioSpectraSources.h,
StudioSpectraPreview.h, SpectraGraphOps.cpp and fire example wrapper.
New tests/spectrafx_functional_asset_test.h and registered fixture,
examples/spectrafx/functional_asset_export.cpp / functional_asset_preview.cpp;
skill, manifest and roadmap updated.

Strict asset v1 codec using engine Json, all authored fields, named
shapes, round-trip float numbers, atomic rejection. Pure Graph v2
FunctionalVolumeOutput, no mixed gas/particles, links or named overrides.
Native catalog and graph edit newFunctional presets; existing generic
property JSON/draft/save. Client/Studio lazy standalone or graph
loading and lifecycle, native preview HDR source and timeline.
Native registration wins; file cache reset per match/project, no hot
reload/package guarantee. Dedicated visual inspector/web controls
and actual native GPU execution pending.

Exact local Json.h/Json.cpp, codec, graph, asset type, presets, scheduler,
test and preview blobs checked. C++20 strict warnings, prior minimal
math/volume subset, minimal Fixed declaration, unused Fixed sections
discarded by linker. 1262504 assertions PASS: 631176 paired optical
samples, exact round-trip/coefficients, invalid JSON fields/ranges/
references, shape enum, max seed and denormal float. 301234 prior
scene/batch/tile assertions PASS. Six 128x128 CPU captures from
serialized graphs, 128 primary/3 shadow. Export example matches
fire JSON bytes. Compact sizes 11300/2231/16602/4021/7093/5910 bytes.
Generated 6 standalone and 6 graph assets for user archive; native
presets and exporter in repo, archive not committed. Visual starting
points only. Full CMake/CTest, native client/Studio/editor/web,
shaders/device, Android A05s, package and catalog NOT RUN.
No main merge/publish. Next: visual inspector, actual native validation
and measured mobile performance.
