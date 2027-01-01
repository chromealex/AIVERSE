# fledge-engine — stage 39: distances, mixed rays and light probes of LumaWeave

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-16.md.

The owner chose to move the 220 headers of the engine that nothing includes to Fledge, not to delete them. Most of these are here.
One text for all backends now, and the headers run it:

- `field_make`, `field_words`, `field_trace`, `field_sparse`: distances to surfaces and rays through them (`LumaWeave*Sdf*.h`).
- `mixed_rays`, `mixed_filter`, `mixed_probes`, `mixed_surface`, `mixed_screen`: rays on the screen, through distances and of the
  hardware together, their light, reflections, materials and less noise (`LumaWeaveHybrid*.h`).
- `probe_light`, `probe_lamps`: light and distances in probes, lamps and shadows for them (`LumaWeaveDdgi*.h`).

What changed around them:

- The sparse trace takes the rows of the grid in its uniforms (352 bytes). `DdgiLightCandidateUniforms` has 48 bytes.
- Metal: textures come right after the images of a kernel, not from slot 4.
- 16 headers that only had shader text are gone. The shader part of `LumaWeaveHybridRadianceQuery.h` had no caller and went too.
- A question with a broken place (NaN weight) between two grids of probes now gets no light. The old text gave it some.

The old text stays in 4 headers: `LumaWeaveHybridMaterialQuery.h`, `LumaWeaveHybridNativeQuery.h` (ray queries wait for Fledge),
`LumaWeaveHybridVirtualTexture.h`, `LumaWeaveHybridTextureFootprint.h` (they need the virtual textures of the model shaders).

Found in the old code: 4 headers did not compile as C++ (`LumaWeaveHybrid{Temporal,Atrous,ContactRays,SoftContactRays}.h`). The trace
through levels, the hit of a surface, the sparse trace, the light of probes and the search of surfaces for them never compiled on Vulkan
(names `layout` and `input`, comparisons of whole vectors). They were repaired in the comparison only. The new ones compile.

Results (Linux container, Vulkan of Mesa in software), old and new with the same input:

- Distances: 110 cases, no difference in any word but for `field_sparse` (3.1e-7 at most). 12 cases rightly write nothing.
- Mixed rays: 184 cases, no difference in any word. The formats of `place_level` and `make_level` were compared as rgba32f.
- Probes: 54 cases. 53 within 4e-7; the other is the NaN weight above.
- NOT compared: `layer_texels` and `groups_of`.

Every changed header of `engine/render` compiles alone, but for `LumaWeaveHybridSdfPlanetPrecision.h`: the fault is in
`LumaWeaveHybridSdfCubeSphere.h` and older than this work.
CTest (Linux Release): 12 of 12 passed: lumaweave_hybrid_ao_{geometry_cooker,gpu_layout,alpha_registry,transmission_math,spatial_mips},
lumaweave_gles_{compute,pbr}, shader_source_storage, compute_twin_catalog, hybrid_ao_scene_policy, spatium_migrations_render,
spatium_ddgi_cell_range. The checks of the old texts in lumaweave_hybrid_ao_gpu_layout look at the generated ones now.

NOT RUN: MSL on a Mac (the slots of these kernels are new there), a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio.

Next: the environment light, water, terrain and cloth kernels, then the passes that draw.
