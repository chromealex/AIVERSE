# fledge-engine — stage 19: three shaders with textures

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-geodesic.md.

- `selection_outline.fdg`, `planar_mirror.fdg` and `sprite_reactive.fdg` in `engine/render/shaders`. The three headers with GLSL and
  MSL before them are gone.
- `tools/fledge/shaders.py` gives the uniform block the same names in both stages: Mesa refuses a program where they differ.
- `FxDisplayShaders.h` stays: `ParticleSystem.cpp` puts the graph of a particle into its text at run time.

Results (Linux container, OpenGL ES of Mesa, software), 100 random scenes for each shader, 160 x 90, LDR and HDR:

- Outline and reactive mask: every number the same to the bit as with the GLSL before.
- Mirror: 71 % the same, the others within 0.0005. The GLSL before read its textures with `mediump`; with `highp` there all are
  the same to the bit.
- All four shaders compile to SPIR-V through the Vulkan backend's translator.
- `tests/render/fledge_shaders.cpp` (CTest `fledge_shaders_gles`) passes. `nemi_client_runtime` builds.

NOT RUN: the MSL on a Mac (`selection_outline_metal`, `selection_window_metal`), drawing in Vulkan, WebGPU and desktop OpenGL, the
whole suite, Studio, and stages 8 to 19 with MSVC, on macOS, iOS and Android.

Next: compute shaders in tools/fledge/shaders.py, then the other passes.
