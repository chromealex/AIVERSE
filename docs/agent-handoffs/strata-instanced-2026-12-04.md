# Instanced mesh and ordered LOD runs

Base a6a406bb3 plus upstream fa999ee7c. Compare repeated geometry against the ordinary instanced control on the same 32 and 64 grids. Require exact captures, real mesh groups and both depth passes. Keep shader transformations, stored-depth recovery and CPU-only static clients intact.

38bfb8346ad83a505bd3452f8b63017a528ba04f integrated upstream docs/strata.md and docs/agents/feature-policy.json. f78974bedfe817fa13a4d27a5836dfd7c7e2caea defines engine/gfx/metal/MetalOrderedRuns.h. Header-only interface, no runtime test yet. Next verify inherited Metal bindings and range replay under validation.

3287a47fac687057b5dd2120e951a10b51bb21f3 adds per-in-flight-frame ICB encoding in engine/gfx/metal/GfxMetal.mm. A validation assertion on samplers without argument buffer support led to cf4178a573830e71372ca095d5cab254cc719d56. 024c39ae8270b175c4b3f717604c8f4faa22f2fa tests invalid spans, failed arguments, firstInstance, stale ticket and reuse in tests/render/metal_two_pass_hiz.mm. The validated run passed in $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/ordered-test.log. ba7b0c21c merges 866ae3350cfa6225730b6985e714e5828842da5b for 2D cooked mesh dispatch. Next run material argument lifetime checks and verify two tickets on the instanced control.

907b3450018d55aad1835c95c425e4a288d74b41 reuses material pages. de047839921204ae1ce25eb48e46bd60339d2262 compacts each page and emits the dispatch range from GPU in engine/gfx/metal/{MetalOrderedRuns.h,GfxMetal.mm}. 195c8a71b5a6a90c6331e69539019aa4e17cafa6 exercises nonoverlap guards and empty ranges. af69c79a5 keeps the unverified Vulkan MeshEXT experiment on codex/strata-vk-table and preserves indexed Vulkan, Hi-Z and LOD in the integration tree. 271f592709a8dc8010656f6866cc696b9dcb1034 adds the Metal upload rings and run readback. MTL_DEBUG_LAYER=1 passed inherited ICB execution, stale tickets, six-frame recovery, seven queued storage uploads, 33 early rows in 22 runs and 67 disoccluded rows in 30 runs. See $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/joined-ordered.log. Next verify actual renderer pages and whole frame wall time.

b01d45120d78867c41bec7920847467838ebbe83 integrated the ordered LOD model path and fallback spans. 72d6cc0f4 streamlined eligibility and table reuse. 1a04d970138db4b43bfd30fcd64409f6b098f748 increased the Metal footprint bound to 12×12 cells and updated docs/strata.md and skills/visuals/aiverse-strata/SKILL.md. The temporary three-object link used incompatible upstream Renderer3D layouts and stopped in RtDeform::releaseAll at shutdown. No timing from that build is accepted. Rebuild all affected translation units on the merged tree.
4cb19b391 integrates 98c6320e4bc7dde624ddf5167274c5909277f715 with 64- and 256-slot ordered scans. 3bce46c98cc2112e0c3a0c44d1c952d26669ccf2 releases scene references on retirement and adds per-page material snapshots in engine/gfx/metal/GfxMetal.mm. Device checks from $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/group-android.log passed both compact modes, Hi-Z, Vulkan backend and four indexed comparisons on Adreno 610. Next validate the final arm64 link and run the full quick suite.

## Build path portability

Stage 9937f131fd2d95a81b6a7aa0bd650867c5aa7f04 updated tools/strata/metal-hiz-scene.py after upstream policy changed. The runner resolves the external volume from the matching build and checks BUILD_VOLUME when provided. Historical command and log paths use symbolic roots, with log digests regenerated over the redacted text. New captures apply the same substitution before staging. Next run the matched scenes and repeat the device check.

## Final matched controls

The M3 Ultra runs the same 1,728 relief instances, seven occluders and 960×540 view in both legs. A uses conventional instancing. B changes only the measured route. The mesh comparison holds the cooked cut and instance capacity fixed. LOD with Hi-Z compares the combined GPU path with instanced CPU LOD. The camera crosses all four detail levels. Every leg warms up for 64 frames, measures 576 queued frames and 24 separate GPU frames and captures 16 poses. There are five A/B/A repetitions per grid and route. The table uses medians across repetitions. Negative means lower frame time relative to the mean of the two control medians. The last column counts rounds in which the enabled leg beat both adjacent controls.

| Mode | Grid | CPU encode A/B/A (ms) | Isolated GPU A/B/A (ms) | Wall A/B/A (ms) | Change | Wins |
|---|---|---|---|---|---|---|
| mesh | 32 | 0.492 / 0.465 / 0.508 | 1.190 / 1.040 / 1.671 | 0.917 / 0.918 / 1.232 | -14.6% | 2/5 |
| lod-hiz | 32 | 1.244 / 1.091 / 1.067 | 1.484 / 1.170 / 1.078 | 1.565 / 1.402 / 1.428 | -6.4% | 2/5 |
| mesh | 64 | 0.525 / 0.506 / 0.511 | 3.863 / 3.284 / 3.029 | 3.472 / 2.892 / 2.761 | -7.2% | 3/5 |
| lod-hiz | 64 | 0.915 / 0.916 / 0.914 | 2.179 / 1.840 / 1.908 | 2.168 / 1.720 / 1.761 | -12.4% | 3/5 |

mesh at 32 segments. API submissions A/B/A 9.000 / 9.000 / 9.000. Enabled logical retests 0.

mesh at 64 segments. API submissions A/B/A 9.000 / 9.000 / 9.000. Enabled logical retests 0.

lod-hiz at 32 segments. API submissions A/B/A 17.000 / 16.000 / 17.000. Enabled logical retests 3463.

lod-hiz at 64 segments. API submissions A/B/A 17.000 / 16.000 / 17.000. Enabled logical retests 3463.

Raw commands, tested SHAs, frame timings and pixel comparisons are in docs/evidence/strata-instanced-{bench,validation,fixtures,adreno,regression}.json and adjacent logs. Mesh dispatches use hardware on Metal. Vulkan runs indexed STRATA, GPU LOD and two-pass Hi-Z on Adreno 610. Experimental Vulkan MeshEXT remains on codex/strata-vk-table. It is outside the release tree.

### Run-to-run variation

Each value compares the enabled wall time with the mean of its own two controls, in chronological order. Positive values indicate regressions.

- mesh 32, -28.7%, -23.0%, -14.6%, +5.1%, +67.2%. Median -14.6%.
- lod-hiz 32, -1.3%, +3.9%, -9.0%, +13.9%, -14.5%. Median -1.3%.
- mesh 64, -12.8%, -12.4%, +6.1%, +4.1%, -25.3%. Median -12.4%.
- lod-hiz 64, -13.1%, -11.2%, -15.4%, -9.0%, -28.0%. Median -13.1%.

Results vary with GPU load. On the 64 grid the second conventional mesh control alone has a lower median than grouped mesh. The data supports workload-specific gains and does not establish a universal speedup. All 60 legs reported zero differing pixels. Reports recorded in 3cd30c523, 9f570c886, d1f330564, 907104393 and a581c9baa. Next run the full Mac quick gate on the integrated tree.

## Shared header compatibility review

The first strict audit identified ten header dependencies across eight owners. Rebuild consumers together because device virtual methods and renderer storage changed. The shared-header review adds no authoring fields, skill arguments, Studio controls or MCP calls for these consumers. Current coverage is shared renderer regression, MCP registry parity and optional-path fallback. Historical platform-specific runs remain historical.

- cpu-renderer. CPU devices inherit unsupported mesh queries and a no-op draw returning false. Software rasterization keeps indexed submissions.
- direct3d-renderer. D3D devices inherit the unsupported mesh path. No D3D mesh pipeline or new Windows validation is claimed.
- model-additive-blending. Additive materials retain their blend state. The grouped opaque route has no new blend mode or serialized material field.
- rt-accel. Optional raster meshlet ranges do not replace vertex/index buffers used for acceleration structure builds.
- quake3-bsp. The borrowed meshlet range defaults to empty. BSP mesh producers can keep supplying indexed ranges without owning a meshlet buffer.
- particle-display-blending. Two-pass visibility applies to rigid opaque raster work. Particle display blending and its controls are unchanged.
- rt-dynamic-geometry. The new rigid draw state does not supply deformation or change the dynamic geometry update contract.
- rt-reflections. The visibility replay API adds no reflection mode, ray query, or change to reflection settings.

The strict audit of 20d3d4c64 also required fresh evidence for the transitive rt-materials-gbuffer prerequisite. Recompiled tests/render/rt_material_tables.cpp and engine/render/RtMaterials.cpp on arm64. rt_material_tables passed, recorded in docs/evidence/strata-instanced-material-tables.json. No new Vulkan G-buffer claim.
