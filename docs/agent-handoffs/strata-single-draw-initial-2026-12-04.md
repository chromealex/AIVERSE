# Single opaque Unlit GLES draw · 2026-12-04

Base 50d66db02f0b97ff8b052de5f83d1044714fa83e. Scope engine/render/ModelShaders.h and tests/render/sun_shadow_slope_glsl_test.cpp. Replace constant per-draw flat interpolants only in the existing single-instance GLES path. Preserve the whole castle, renderer quality, material shading and all other APIs. Verify shader pairs and measure on hardware before reporting an improvement. No production tests yet.
