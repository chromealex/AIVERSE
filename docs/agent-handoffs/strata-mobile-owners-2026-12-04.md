# STRATA shared renderer compatibility · 2026-12-04

Head fbff3025af125f84734512da5b13ef04248bae19. Reviewed engine/render/Renderer3D.h and engine/render/SurfaceGBuffer.h consumers. Updated docs/features/ manifests for particle-display-blending, rt-accel, rt-dynamic-geometry, rt-reflections, rt-materials-gbuffer and docs/evidence/strata-mobile-owners-20261204.{json,log.txt}.

rt_material_tables passed standalone. CTest passed 4/4 (rt_scene_contract, rt_deform_visibility_caster, additive_blend_frame and client_hybrid_ao_frame) in 22.39 s. Shared API compatibility only. No new Vulkan or mobile measurements. Next run the merged Mac quick suite before integration.
