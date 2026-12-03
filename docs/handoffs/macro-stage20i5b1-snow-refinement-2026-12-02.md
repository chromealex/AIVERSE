# MACRO Stage 20I5B1 — physical snow refinement

Canonical cross-owner handoff: [PHYSIS / TerraWeave / MACRO Stage 20I5B1](../agent-handoffs/physis-snowpack-stage20i5b1-2026-12-02.md).

Implementation: `cba3af2c5da3fb1d091a60d54b4a84a4909a32f2`. Opt-in physical nested planar tiles, symmetric seam segments, shared render/SpatialWorld/Box3D/GI triangle list and MACRO material buckets. Exact standalone Clang/GCC UBSan PASS, 1472 stitched configurations / 7419008 triangles / 4000 plans across both. 17 source checks PASS. Native, GPU, Studio and visual/performance NOT RUN. Planet fine geometry and material/seam work pending in 20I5B2. No main merge.
