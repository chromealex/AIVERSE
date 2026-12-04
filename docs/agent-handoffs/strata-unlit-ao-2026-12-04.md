# Metal indirect AO, 2026-12-04

Implementation 44d761794c615e56cea6bf276c7bf267e598e6e0.
engine/render/SurfaceGBuffer.h exports the ordinary lit branch's diffuse
lobe and transmission before sharing the fog finish. Unlit and unsupported
BRDFs retain the invalid sentinel. No uniform, asset or MRT format change.
tests/render/rt_gbuffer_shader_compile.cpp adds indirect MRT permutations.
Local arm64 clang++ with glslang and VkShaderCompiler passed 251 checks.
Rebuilt aiverse_client_hybrid_ao_frame and ran CTest -R '^client_hybrid_ao_frame$'
on M3 Ultra Metal. Passed 1/1 in 20.52 s after the prior compile failure.
git diff --check passed. Next run the complete Mac quick gate on the
combined mobile lighting tree before any main integration.
