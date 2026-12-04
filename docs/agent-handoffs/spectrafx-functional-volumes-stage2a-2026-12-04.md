# Functional Volumes stage 2A — visual shape correction

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 0ca4a2f429a9b7a83d2175a136f81ea57fec5c5d.
User rejected previous illustrative fire as unrealistic. Changes:
engine/fx/SpectraFunctionalVolume.h adds generic tapered column support,
travelling bend/noise warp, surface erosion, edge exponent and approximate
thermal color/cooling. examples/spectrafx/functional_fire.h uses an anchored
root, nine timed tapered parts and a ground mask. tests/spectrafx_functional_volume_test.cpp
adds tapered support, cooling and validation checks. docs/spectrafx-functional-volumes.md
records next visual acceptance steps. Existing ellipsoid/default RGB path
remains; noise behavior on explicitly noisy parts changes. No GPU backend or
calibrated blackbody, smoke lighting, physical simulation or atlas added.

Tests: NOT RUN; fixture is still not wired into CMake. No current-source
native capture or Android profiling. The first illustrative previews were
rejected; this stage has not established improved visual quality.
Next: native reference capture and comparison; GPU renderer, coherent
reaction fronts and scattering; graph codec/MCP/Studio and device acceptance.
No merge/publish.
