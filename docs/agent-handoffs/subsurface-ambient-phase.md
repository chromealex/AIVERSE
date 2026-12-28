# G2 diffuse transmission

Implementation 8c25c861ce3970d457a1f598ae67c22c535291f5, based on 35d6474209.
In `engine/render/SubsurfaceShaders.h` the GLSL and MSL cores now apply the phase function to directional light only. The far diffuse hemisphere, dynamic GI and ray hits retain tint and exit Fresnel. Mapped thin sheets retain absorption. No material schema, saved data or binding changes.

- Ran the shader block of `tests/render/subsurface_tests.cpp` in isolation with glslang and the engine Vulkan translator. 118 checks passed, 33 permutations each for GLSL ES 300, desktop 330 and SPIR-V, including HDR compilation. A standalone full-test link without the engine entry point failed. The complete native suite was not run.
- Apple Software Renderer, RGBA32F, 64 by 64 pixels. Compared old and new `aiverseSssSunAmbient` with thin=1, white tint, IOR 1.4, ambient transmission on, occlusion and visibility 1, white rear hemisphere, black front hemisphere and zero solar irradiance. With V=N and L switching between N and -N, the absolute change in red for g=0.2, 0.4, 0.6 and 0.8 was 1.283, 3.483, 9.570 and 15.496 before, zero for all four after. Direct phase still differs for the two directions.
- External GENESIS captures use this shader header on its pinned SDK GL backend. They exercise the custom port material, not the full model raster or RT pipeline.
- The manifest had a stale Modeling export evidence path. Confirmed the subsurface writer in `libraries/modeling/Export.cpp` and corrected the references.

Metal source checked only. Next run the complete native subsurface target, Metal frame parity and the merged-tree Mac quick gate before integration. No release or site changes.
