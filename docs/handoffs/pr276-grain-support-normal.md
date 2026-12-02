# Material normal at the grain support site

The native MACRO M3 view and its directional micro-shadow now sample the owning glTF normal map at each jittered grain centre. Signed height puts the centre on the substrate. The chart Jacobian carries the normal axis into the physical frame. Surface shading transports residual normal variation onto the hit. Material mixtures repeat the primary intersection with its own normal texture, BC5 interpretation, scale and signed height.

Implementation stages: `9d7b4165c` (normal geometry), `9c14cdf76` (dense height budget), `ff7a6545e` (height range and candidate rejection). Exact tested integrated tree: `6e8c4f904`.

Apple M3 Ultra, native Metal HDR and D32, glTF importer, 256 × 256 test swatches. CTest passed `macro_analytic`, `macro_scene`, `macro_particle_material_mix_metal`, and `macro_explicit_grain_substrate_metal`. Ten production material-pair permutations linked with glslangValidator GLES3. On constant signed height and identical seeds, opposing normal maps changed 27,277 of 65,536 D32 samples by over 32 ULP. A zero normal scale produced a byte-identical flat depth buffer. All 65,536 samples reprojected within four ULP for a mirrored chart and a 90° chart rotation. With two separate material normals 36,043 of 36,053 resolved colour interiors matched the selected material's D32 within two ULP.

A separate CPU test transformed 5,013,504 points across ellipsoids, needles and conservative crystal cylinders. It includes a major/minor radius ratio of 18.4, heights up to 1.6 cells, eight tilt azimuths and four inclinations. Max projected radius divided by source radius was 1.000000119. Max vertical displacement divided by the authored bound was 1. The source-disk rejection allows a squared-radius factor of 1.00001 on both view and local-light rays. Local sunlight uses the same shape as the view. Terrain shadow-map casting still follows the external model silhouette.

Capture: `docs/evidence/macro-sand-grass-20261202/grain-support-normal.webp`. Native repeat: build `aiverse_macro_analytic_tests`, `aiverse_macro_scene_tests`, `aiverse_macro_renderer_materials_metal`, then run CTest on the four names above. The merged-tree Mac quick gate remains with the main integrator.

The grazing-rim follow-up `620544edd` starts the analytic ray at the lower support bound and clips descending local pore rays. The same four CTest cases passed, retaining the D32 counts above. At fixed height and light, reversing the site normal changed local visibility by more than five percentage points for 99 of 1,600 sampled receivers.
