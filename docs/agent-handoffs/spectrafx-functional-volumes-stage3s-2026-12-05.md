# Stage 3S — single-traversal filtered continuous LOD

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture/benchmark head: 4f197e7282419f1f4257fafe348df37007bd56d5.
Modified engine/fx/SpectraFunctionalSheet.h, SpectraFunctionalOptics.h,
SpectraFunctionalTransport.h, SpectraFunctionalVolume.h,
SpectraFunctionalRenderShaders.h, SpectraGpuVolumeRenderer.h,
SpectraFunctionalRayPlan.h; examples/spectrafx/functional_fire_preview.cpp,
functional_filtered_lod_benchmark.cpp; new filtered LOD test header
registered in existing functional fixture; skill, manifest and roadmap.

One field traversal at fractional LOD via weighted octaves, deformation,
transport, cavity/breakup and per-part activation. Integer path shared;
exact adjacent-tier optical blend retained. filteredContinuousLod=true
opts into filtered levels >=1; filteredFirstTransition=true experimental
all levels. Header global mask word bit16 selects filter, low16 masks.
No extra GPU allocation or stride. Existing upper-tier conservative bounds.
CPU sampleFiltered and marchContinuous(...,light,true) / planned variant.
Not exact optical or normalized velocity interpolation. Integer
pre-stage floating-point bit parity not claimed.

Exact eight local CPU/preset/test/benchmark Git blobs verified, including
unchanged Lighting and preset. Minimal dependency subset only, C++17
-O3 -Wall -Wextra -Werror. 473386 standalone contract assertions PASS;
70227 fractional midpoint comparisons. Field RGB L1 vs current
crossfade .5/1.5/2.5: 1.0946/.1244/.0560; density .2712/.0237/.0071.
Max sampled density difference at tier+0.0001: .001028.
Single-thread median five runs x 348480 samples reference/filtered ms:
459.50/301.21, 650.59/337.40, 685.57/360.18. Not GPU performance.
Six 128x160 CPU stills and seven 1..3 transition frames (reverse loop)
from local reference driver using exact Field/preset, uniform 96
primary and 2 shadow steps, same side lighting and fixed time/camera.
Display MAE /255 .008583/.001438/.000446; max 129/31/9. .5 has too much
localized distortion, hence default first-transition fallback.
Full checkout/engine CMake/CTest, native fixture, shader compile,
GPU execution, GPU timing, Studio, GLES/A05s and catalog NOT RUN.
No merge/publish, no photorealistic acceptance.
Next: native shader compilation and GPU measurements; improve .5
quality, scene/graph/editor integration.
