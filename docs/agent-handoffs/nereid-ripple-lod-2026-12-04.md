# NEREID adaptive event ripple / wake LOD — 2026-12-04

Base 2f2cdac0cb1598c9b87613c24b5ba7712232b445. Branch codex/nereid-ripple-lod-dec04 preserves earlier CI.

Added analytic radial Gaussian footprint approximation to existing opt-in mobile optics on marked ring geometry. Original exp(-2r²) widened by variance ratio 1+footprint²/3, amplitude inverse square root, slope divided by variance ratio. Filter ramp 0.1–0.35 m/pixel. Whole subpixel event fades based on footprint/(radius+0.5), skips at ratio 4. Directional wake transverse stretch scales the filter while retaining its authored mask. Actual two-dimensional coverage is approximate; no exact final image claim. Full-resolution color/depth, simulation, packet ownership, Metal and nearby/unmarked water unchanged. No new allocations/uniforms.

Tests: isolated shared GLSL GPU helper compares 820 parameter combinations against analytic CPU reference; full shader same-optics A/B covers circular/elliptical wakes, 0.5/4/24m radii, near/unmarked parity, distant zero-distortion alpha and reports RGB/transitional alpha. Registered both in focused CI. Native compilation and execution pending, physical performance unmeasured. No automatic promotion or main merge.

Changed paths: engine/render/{Shaders.h,NereidRippleLodShaders.h}, tests/render/{nereid_gles_parity.cpp,nereid_gles_ripple_lod.cpp}, CMakeLists.txt, focused CI/runner, docs/nereid/ocean-lod.md, this handoff.
