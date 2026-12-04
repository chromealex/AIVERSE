# Indirect diffuse compilation, 2026-12-04

Head 791a98414b93c3f5a611daf4150958ed3e23a747. ModelShaders.h narrowed the scope of thin, diff and amb used after fog by SurfaceGBuffer.h. Mac quick built, CTest 622 passed, six skipped, client_hybrid_ao_frame failed to compile the Metal ordinary diffuse output. No integration. The prior GLSL check covered specular MRT but missed indirect diffuse.
Next fix both injections, expand tests/render/rt_gbuffer_shader_compile.cpp and rerun the affected Metal test and full quick gate. No public ABI or content change.
