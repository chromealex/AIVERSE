# NEREID procedural whitewater LOD — 2026-12-04

Base 398bc91ac209d133e33374fe0782e0d5af978a7d, branch codex/nereid-foam-lod-dec04. Separate branch preserves earlier CI.

Added smooth frequency filtering to the existing opt-in mobile optics candidate for marked ring geometry. The screen-space metric uses derivatives of both actual transported current phases before divergent foam branches, authored noise scale and distance gating. Skip unresolved octave noise and all rapid noise once the base band is unresolved. Preserve approximate mean whitewater coverage multiplied by original hydraulic intensity (0.22/0.18/0.16 by detail). The exact full function remains for near/unmarked water; full shader, Metal, flow texture sampling, geometry, shoreline mask and simulation untouched. Far RGB and intermediate refracted alpha may change. The mean is approximate and not an exact average for bounded dual-phase currents.

Local numeric calibration: a deterministic NumPy reference sampled 300,000 world positions and random unit current headings, evaluated the original procedural field in float64 and measured mean smoothstep coverage 0.224057 / 0.182251 / 0.156201 (low/medium/high detail). Rounded candidate means above; these are not shader GPU results or final-scene quality evidence.

Tests: actual shared GLSL helper EGL probe for 201 footprints and three mean coverage levels; production full-shader same-optics A/B via --foam-lod covering SDR/HDR shader variants, fixed/current-map flow, near/unmarked exact and distant zero-distortion alpha, reporting transitional alpha and RGB differences. Both CTests added to focused CI. Native compilation and execution pending, physical performance unmeasured. No Auto promotion or main merge.

Changed paths: engine/render/{Shaders.h,NereidFoamLodShaders.h}, tests/render/{nereid_gles_parity.cpp,nereid_gles_foam_lod.cpp}, CMakeLists.txt, focused CI/runner, docs/nereid/ocean-lod.md, this handoff.
