# Fledge in the engine

From version 6.0.0 the engine moves from C++ to [Fledge](https://github.com/chromealex/fledge), one module at a time.
A module is written in Fledge, compared with the C++ it takes the place of, and then the C++ is deleted. The engine
works after every step.

## First: what Fledge already has

The engine keeps no copies of algorithms (owner, 2026-12-28). Before each part, and before you write a line:

1. Fetch `main` of the Fledge repository and look into `packages/` and `std/` for what the part does.
2. If a package has it, call the package and delete the C++ of the engine. Do not port that C++.
3. If a package has most of it, or has it too slow, or lacks an option: extend the package with a pull request to
   [chromealex/fledge](https://github.com/chromealex/fledge), then use it here.
4. If nothing has it and it is an algorithm that others can use (search, geometry, packing, codecs), it goes into a package by a
   pull request too. `engine/fledge` holds only what belongs to this engine: its formats, rules and glue. A module may
   wait here until its pull request is merged; the page of its area says so.

The result has to run as fast as the C++ or library it takes the place of, or faster (owner, 2026-12-28). Measure both on
the same data. A part that is slower is not done: speed up the package or the module, and if the language or its compiler is the
limit, write down what exactly it lacks.

## What has moved

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Fewer triangles for AutoLOD, STRATA, modeling and VIVID | package `decimate` | meshoptimizer 1.3, simplifier |
| Surfaces laid flat for light maps and the `unwrap` modifier | package `unwrap` | xatlas |
| Fonts of the UI, localization, 3D text and Studio labels | package `glyphs` | stb_truetype 1.26 |
| Booleans and Voronoi cells of the modeling library | `engine/fledge/solids.fdg` | C++ of `libraries/modeling` |
| Bevels and symmetry of the modeling library | `engine/fledge/bevel.fdg`, `solids.fdg` | C++ of `libraries/modeling` |
| Weld, neighbours, solidify and extrude of the modeling library | `engine/fledge/mesh_edit.fdg` | C++ of `libraries/modeling`, `meshTopology` |
| Curves, sweep, loft and lathe of the modeling library | `engine/fledge/curves.fdg` | C++ of `libraries/modeling` |
| Plain shapes, modifiers and collision fits of the modeling library | `engine/fledge/shapes.fdg` | C++ of `libraries/modeling` |
| Smooth subdivision and bevels of convex meshes | `engine/fledge/rounding.fdg` | C++ of `libraries/modeling` |
| Delaunay triangulations in the plane and in space, exact signs | package `geometry` (`delaunay`, `exact`) | C++ of `engine/spatial` |
| Sphere of nearly equal cells, steps between the cells of a sphere | `engine/fledge/geodesic.fdg` | C++ of `engine/spatial/SphereTopology.h` |
| Generators of houses, rooms, stairs, fences, trees, bushes and rocks | `engine/fledge/generators.fdg`, `buildings.fdg`, `plants.fdg`, `model_text.fdg` | C++ of `libraries/modeling` |
| Silhouettes of pictures: clean masks, outlines, turned profiles | `engine/fledge/silhouettes.fdg` | C++ of `libraries/modeling` |
| Text and SVG as flat outlines | `engine/fledge/contours.fdg`, `svg.fdg` | C++ of `libraries/modeling` |
| Regions, caps and bevels of solid text, SVG and outlines | `engine/fledge/outlines.fdg` | C++ of `libraries/modeling` |
| Navigation mesh from triangles | package `navigation/ground`, `engine/fledge/nav_ground.fdg` | `engine/nav/NavMeshGeneration.h`, `GpuNavGeneration.h` |
| Rectangles and portals of a navigation mesh | `engine/fledge/nav_rooms.fdg` | C++ of `engine/nav/NavMesh.h` |
| Paths over a navigation mesh: search, off-mesh links, funnel | `engine/fledge/nav_path.fdg` | C++ of `engine/nav/NavMesh.h` |
| Right-to-left text: UTF-8, joined Arabic letters, the order of a line | `engine/fledge/text_direction.fdg` | C++ of `engine/i18n/TextDirection.cpp` |
| Language tags, plural forms, placeholders, pseudo-localization, keys in UI markup | `engine/fledge/locale_text.fdg` | C++ of `engine/i18n/Localization.cpp` |
| What MARKUP takes out of texts and pictures before they leave the device | `engine/fledge/redact.fdg` | C++ of `engine/markup/MarkupRedact.h` |
| JSON of game data with comments, rules.json put together from its files, entries that extend others | `engine/fledge/game_data.fdg` | C++ of `engine/data/JsonCompose.cpp` |
| Tables of texts, their checks, the round trip of a translation, texts of the data of a game | `engine/fledge/string_table.fdg` | C++ of `engine/i18n/{Translation,SourceStrings}.cpp`, half of `Localization.cpp` and `ProjectLocalization.cpp` |
| SHA-256, HMAC, CRC-32, Adler-32, base64, hex, PNG files without compression | `engine/fledge/digests.fdg` | C++ of `engine/data/{Sha256,Base64,Checksums,PngWriter}.h`, `engine/meta/Encoding.cpp`, `engine/pack/Sha256.cpp` |
| Shader of the gradient sky | `engine/render/shaders/sky_dome.fdg`, `colour.fdg` | GLSL and MSL of `SkyDomeShaders.h` |
| Shaders of the selection outline, plane mirrors and the reactive mask of water sprites and particles | `engine/render/shaders/selection_outline.fdg`, `planar_mirror.fdg`, `sprite_reactive.fdg` | GLSL and MSL of `engine/render` |
| Shaders that draw particles: quads, multiplied ones, many sources in one buffer, records of the GPU, display colours, round dots, snow crystals, small clouds | `engine/render/shaders/particle_*.fdg` with `particle_look.fdg` and `crystal.fdg` | GLSL and MSL of `engine/fx` |
| What a shader graph of particles is put into: quads, display colours, particles of the GPU | `engine/render/shaders/particle_graph*.fdg` with `graph_hole.fdg` | `engine/fx/ParticleShaders.h`, `FxDisplayShaders.h` |
| Shapes, skin and sculpting of VIVID | `engine/compute/shaders/vivid.fdg`, `engine/render/shaders/sculpt_id.fdg`, `sculpt_mask.fdg` | `VividComputeShaders.h`, `GpuMorphMeshShaders.h` |
| Triangles for the rays of LumaWeave from vertices on the GPU | `engine/compute/shaders/ray_casters.fdg` | `GiGpuCasterVulkanShaders.h`, the MSL in `GiGpuCasterRefitMetal.h` and `GiGpuClusterCasterBatch.h` |
| The light of LumaWeave: rays through the tree (holes, relief, grains, terrain), direct light, shadows from maps, less noise, adding it to the scene; its lights where a reflected ray hits | `engine/compute/shaders/luma_rays.fdg`, `luma_light.fdg`, `luma_direct.fdg`, `shadow_page.fdg`, `luma_denoise.fdg`, `luma_screen.fdg`, `engine/render/shaders/luma_compose.fdg` | `LumaWeaveVulkanShaders.h`, `LumaWeave*MetalShader.h`, `LumaWeaveMetal*Common.h`, `LumaWeaveShadowKernel.h`, `LumaWeaveHdrCompositeShader.h`, `GiGpuBvh{Vulkan,Metal}*Shader.h` |
| Light that bounces in small scenes, for the probes | `engine/compute/shaders/bounced_light.fdg` | `GiGpuSmallSceneShaders.h`, `GiGpuVulkanShaders.h` |
| The ambient shade of LumaWeave: its tree, rays, sums, less noise, adding it to the picture | `engine/compute/shaders/ao_scene.fdg`, `ao_tree.fdg`, `ao_trace.fdg`, `ao_screen.fdg`, `ao_hardware.fdg` | the GLSL and MSL in 20 headers `LumaWeaveHybridAo*.h`, `LumaWeaveHybridAoAlphaTrace.h`, `engine/spatial/MortonKeyMergeShader.h` |
| Distances to surfaces of LumaWeave and rays through them | `engine/compute/shaders/field_make.fdg`, `field_words.fdg`, `field_trace.fdg`, `field_sparse.fdg` | the GLSL and MSL in the `LumaWeave*Sdf*.h` headers |
| The mixed rays of LumaWeave: screen, distances and hardware together, reflections, materials, less noise | `engine/compute/shaders/mixed_rays.fdg`, `mixed_filter.fdg`, `mixed_probes.fdg`, `mixed_surface.fdg`, `mixed_screen.fdg` | the GLSL and MSL in 36 headers `LumaWeaveHybrid*.h` |
| Light probes of LumaWeave (DDGI) with their lamps and shadows | `engine/compute/shaders/probe_light.fdg`, `probe_lamps.fdg` | the GLSL and MSL in 27 headers `LumaWeaveDdgi*.h` |
| Cloth and the LIQUA fluids: their meshes, depth and thickness, smoothing, the picture | `engine/render/shaders/cloth_draw.fdg`, `liqua_draw.fdg` | `ClothShaders.h`, `LiquaShaders.h` |
| Marks on the ground, and the modules of the scene: frame, fog, shadow of the sun, lamps, baked light, probes | `engine/render/shaders/ground_marks.fdg`, `scene.fdg`, `sun_shadow.fdg`, `lamp_light.fdg` | `GameGroundFxShaders.h` |
| The terrain with its layers, wind, wetness and light, in 29 programs | `engine/render/shaders/terrain.fdg` with `loose_tiles.fdg`, `height_shadow.fdg`, `probe_boxes.fdg`, `sun_pages.fdg` | `GameTerrainShaders.h` and the change of its text at run time |
| Planets: land, sea with waves, air | `engine/render/shaders/planet.fdg`, `planet_sky.fdg`, `nereid_waves.fdg` | `GamePlanetShaders.h` |
| Paint on the ground, fields of values, the sheet of the fog of war | `engine/render/shaders/game_paint.fdg`, `value_field.fdg`, `fog_sheet.fdg` | the texts in `GamePaintLayers.cpp`, `GameFieldView.cpp`, `VisibilityField.cpp`, `FogStyle.h` |
| Local fog, tornadoes, the hurricane, dust, rain and snow | `engine/render/shaders/local_fog.fdg`, `weather_volumes.fdg`, `volume_noise.fdg` | `LocalFogShaders.h`, `WeatherVolumeShaders.h` |
| Sprites, their shadows and puddles | `engine/render/shaders/sprite_draw.fdg`, `water_mirror.fdg` | `SpriteShaders.h` |
| The physical sky: air, clouds, rays, moon and stars | `engine/render/shaders/physical_sky.fdg`, `air.fdg`, `night_sky.fdg`, `night_view.fdg` | `PhysicalSkyShaders.h` |
| The spectral sea of NEREID: waves, foam, surface, shore, light under water | `engine/render/shaders/sea_*.fdg` | the GLSL of `NereidSea.h` and `NereidSeaWaves.h`, `PortableShader.h` |
| Screen effects of PRISMA | 32 programs in `prisma_bloom`, `prisma_edges`, `prisma_exposure`, `prisma_focus`, `prisma_motion`, `prisma_rays`, and `prisma_composite` with 25 switches and a hole for a shader graph | `PrismaShaders.h`, `PrismaShadersExtra.h`, `PrismaMacroFocusShaders.h`, `RtReflectionComposite.h` |
| Screen lighting of PRISMA, lamps and the small programs of the renderer | `prisma_light` (5 programs), `lamp_draw` (ground map with its page shadows, glow, contact, beam), `probe_filter`, `scene_copy`, `scene_flat`, `flat_draw`; library `local_pages` | `PrismaScreenLightingShaders.h`, `ScreenLightingShaders.h` and the texts in `Shaders.h`, `LightShaders.h`, `ReflectionProbeShaders.h`, `VirtualShadowLightMapShader.h` |
| Which pages of shadows a picture needs, the relief of a map in a page, page shadows for scenes with shaders of their own | `page_views` (4 programs), library `sun_own`; `page_probe` is for tests | `SunShadow{Feedback,Sampling,Selection,Terrain}Shaders.h`, `VirtualShadowLocal{Feedback,Sampling}Shaders.h`, the texts in `SunVirtualShadows.h` and those it gave to its hosts, `VirtualShadowDepthAtlas.h` |
| Velocity and reactive coverage of moving models | `object_motion` (5 programs), `object_cover` (4); libraries `model_pose` (skin, morph targets, clips) and `model_cover` (LOD pattern, dissolve, aperture, cutoff) | `Renderer3DMotionShaders.h`, `Renderer3DReactiveShaders.h` |
| Lit surfaces and NEREID water | `lit` (one program, its variants by defines); libraries `screen_rays`, `nereid_lod`, `page_lamps` | `kLit*` in `Shaders.h`, `NereidWaveShaders.h`, `NereidFoamLodShaders.h`, `NereidRippleLodShaders.h`, `NereidWakeBudgetShaders.h`, `MacroTileMeshShaders.h`, the mesh part of the sun page and page lamp injectors |
| Shadows and page feedback of models | `model_shadow`, `model_feedback`, `page_requests`; libraries `model_shape`, `model_graph`, `page_feedback` | `kModelShadow*` in `ModelShaders.h`, the texts in `VirtualTextureDeformedFeedback.h`, `VirtualTextureFeedbackProgram.h`, `VirtualTextureFeedback.h` |
| The colour of models: PBR and unlit, skin, eyes, hair, cloth, snow, light that goes in, environment, probes, light maps, virtual textures, shader graphs, G-buffer, page shadows, debug views | `model_draw`; libraries `model_people`, `model_inner`, `room_probes`, `probe_grid`, `sky_picture`, `virtual_pages`. `ModelProgram.h` makes the texts of a variant | `ModelShaders.h`, `BakedShaders.h` and what put more text into them: `SubsurfaceShaders.h`, `SurfaceGBuffer.h`, `ReflectionProbeShaders.h`, `ModelVirtualTextureSampling.h`, `VirtualShadowSurfaceShaders.h`, `SunShadowSamplingShaders.h` |
| MACRO on models: grains, heights, both, sediment, edges of particles, slabs, surfaces for rays, tiles | the program `macro` of `model_draw`; libraries `model_macro`, `macro_look`, `macro_hit`, `macro_height`, `macro_grains`, `macro_graph`, `macro_mix`, `macro_sediment`, `macro_slab` | `MacroModelReceiverShaders.h`, `MacroParticleMixShaders.h`, `MacroSedimentSampling.h`, `MacroSlabTransmissionShaders.h`, `MacroTileModelShaders.h`, `MacroSurfaceRayModelShaders.h` |
| MACRO between pictures: the history of each owner, a ray through the relief of a graph now and in the frame before | `macro_history` (2 programs, their variants by defines), library `macro_trace`; `macro_trace_check` is for tests. `MacroHistoryProgram.h` makes the texts of a variant, `MacroSurfaceRayText.h` those of a graph | `PrismaMacro{Receiver,PlanarResolve,TriangleResolve,TriangleLargeResolve,TriangleVirtualResolve}Shaders.h`, `MacroSurfaceRayGpu.h` |
| MACRO on the screen: grains in the samples of a pixel, their sum, tiles: capture, putting together, soft edges | `engine/compute/shaders/macro_screen.fdg` (5 kernels) | `MacroScreenResolveShaders.h`, `MacroTile{Capture,Composition,Feather}Shaders.h`, the texts in `MacroGpuScreen.cpp` |
| Reflections of rays without noise (over frames, over neighbours, to the full size), and models that bend for the structure that rays search | `engine/compute/shaders/rt_denoise.fdg` (3 kernels), `rt_deform.fdg` (2) | `RtDenoiseShaders.h`, the texts in `RtDeform.cpp` |
| Rays of the graphics card through a scene: what they meet (materials, holes, corners), reflections and glass with their light, the debug view, rays from a list for LumaWeave | `engine/render/shaders/ray_mirror.fdg`, `ray_asks.fdg` (4 kernels), `ray_view_draw.fdg`, `engine/compute/shaders/ray_view.fdg`; library `ray_things`. Light, sky, rooms and thin materials are the functions of the models: `lamp_light`, `probe_boxes`, `room_probes`, `sky_picture`, `model_inner` | `RtReflectionShaders.h`, `RtReflectionShadersMetal.h`, `RtHitShading.h`, `RtGeometryShaders.h`, `RtTraversalShaders.h`, `RtDebugShaders.h`, `RtDebugShadersMetal.h`, `LightShaders.h`, `GiDynamicShaders.h`, `ReflectionProbeShaders.h`, `ModelEnvironmentShaders.h`, the texts in `LumaWeaveHybrid{MaterialQuery,NativeQuery}.h` and `LumaWeaveHybridAoNativeOpaqueValidation.h` |
| Wind in crowns and in the parts of plants, plants that lie down under feet: functions that a shader graph of the engine calls (`Program::glslFunctions`) | `crown_wind`, `wind_rig`, `ground_tread` | the texts in `TerraWeaveVertexWind.h`, `WindRigShader.h`, `GroundTread.h` |
| Depth of a scene for particles, colours of pages for rays of LumaWeave | `engine/compute/shaders/depth_copy.fdg`, `hybrid_pages` (a kernel) | the text in `SpectraDepthCollision.h`, `engine/gfx/VirtualTextureSampling.h`, `LumaWeaveHybridTextureFootprint.h` |
| The ground of large worlds: near and far maps, materials from arrays or virtual textures, LumaWeave receivers, page requests, lamps, tiles, MACRO colours, grains and heights | `land` (4 programs, their variants by defines); libraries `land_cells`, `land_layers`, `land_relief`, `ground_light`. `LandProgram.h` makes the texts of a variant; `ground_probe` and `macro_chart` are for tests and the material microscope | 15 headers `GeometryClipmap*Shaders.h`, `TerrainControlSamplingShaders.h`, `TerrainControlAppearanceChartShaders.h`, `TerrainPbrShaders.h`, `MacroBoundedReliefSearchShaders.h`, `MacroAppearanceShaders.h`, `MacroAnalyticShaders.h`, `MacroReliefShaders.h`, `MacroCompositeShaders.h`, `MacroCrystalShaders.h`, the texts of `StochasticTileSampling.h` |
| The interface, the canvas, the splash, Spine, overlays of the game, the video overlay | `engine/render/shaders/ui_draw.fdg`, `canvas_draw.fdg`, `engine/compute/shaders/flat_quads.fdg`, `overlay_draw.fdg` | `SplashShaders.h`, `SpineShaders.h`, `GameOverlayShaders.h`, the texts in `UiRender.cpp`, `UiLinear.cpp`, `RenderTexture.cpp`, `VideoOverlay.h` |
| Cameras: panorama, photo, layers, the picture of a phone behind AR | `engine/render/shaders/camera_draw.fdg` | the texts in `Camera*.h`, `ArCameraBackground.h` |
| The light of the sky in all roughness bands; rings on the water that a view sees | `engine/compute/shaders/sky_light.fdg`, `ripples.fdg` | the texts in `EnvironmentIblGpu.h`, `NereidRippleGpu*.h` |
| What the shaders of texture graphs call: noise, the patterns, MACRO relief, formulas | `engine/render/shaders/texture_patterns.fdg`, `macro_morph.fdg`, `texture_formula.fdg` | `TextureGraphGpuPatterns.h`, texts in `engine/render/graph` |
| Compute shaders of magnets, resonance, shadows that carry, the LIQUA fluids, voxels of a mesh, convex hulls, sliding ground, heat and splats; cells, lines and ways on a planet, ORCA, ways through gates, points on a sphere, distances to simple bodies and meshes; trees of boxes and voxels, grids, casts and swept boxes, pairs of convex bodies, Delaunay fans, portals, occluders, casters of shadows; the draw commands of a scene, what is hidden behind the last picture, the clusters of STRATA | `engine/compute/shaders/*.fdg` | GLSL and MSL text in the headers of their twins (`Gpu*.h`) |
| Planar geometry, Voronoi, contact faces and their cache, sweeps | package `geometry` (no caller in the engine) | `Geometry2D.h`, `GeometryClip.h`, `Voronoi.h`, `GeometryManifold.h`, `GeometryContactCache.h`, `GeometrySweep.h` of `libraries` |
| Distributions, sequences and even points | `random`, package `sampling` (no caller in the engine) | `RandomSampling.h`, `RandomSequences.h`, `SpatialSampling.h`, `BlueNoise.h` of `libraries` |
| Grids: distances, connected parts, spreading values, masks, watershed; the same in space | package `grid` | `Grid.h`, `GridFields.h`, `GridSimd.h`, `GridVolume.h`, `GridWatershed.h` of `libraries` |
| Noise: value, gradient, simplex, cellular, octaves, warp, curl | package `noise` | `Noise.h`, `NoiseBatch.h`, `NoiseSimd.h` of `libraries` |
| Numbers beyond 64 bits and their text in 13 languages | package `bignum` | `strategy/BigNumber.h` of `libraries` |
| Walks, order, cheapest ways and parts of graphs | package `graphs` | `engine/core/Graphs.h`, `GraphFlow.h`, `GraphAnalysis.h` |
| The search for a move in games of two sides, for Fledge code only | package `gametree` | `bots/TurnSearch.h` of `libraries` |
| How far apart convex bodies are, how deep in each other; rays, overlaps and nearest points of simple shapes | package `geometry` | `Geometry3D.h`, `GeometryDistance.h`, `GeometryConvex.h`, `GeometryEPA.h`, `GpuConvexReference.h` of `libraries` |
| Boxes that move, all pairs that meet, for Fledge code only | package `spatial` | `DynamicAabbTree.h`, `SweepAndPrune.h`, `IncrementalSap.h` of `engine/spatial` |
| Compression in the format of zstd | package `zstd` | `third_party/zstd` |
| Triangle order for the vertex cache | `engine/fledge/triangle_order.fdg` | meshoptimizer 1.3, vertex cache |

## Areas

Several sessions move code at the same time. Each works on its own branch in the code of its area and brings every
finished stage to the shared branch of the port. The first table above has the parts from before the split.

`tools/fledge/translate.py` turns plain C++ into a first Fledge version: [translate.md](fledge/translate.md).

`python3 tools/fledge/progress.py` counts how much of each area has moved (`all`), and how much is written, with the C++ that only waits for its callers (`written`). Every report to the owner names the whole
percentage.

| Area | Code |
| --- | --- |
| [core](fledge/core.md) | navigation, spatial search, geometry, `core`, `data`, `pack`, `bake`, `i18n`, `markup`, `meta`, `roads`, `mods`, `atlas`, `assets`, `pulse`, `livepatch`, `collab` |
| [render](fledge/render.md) | `render`, `compute` and what is left of the shaders |
| [gfx](fledge/gfx.md) | `gfx` |
| [view](fledge/view.md) | `view`, `fx`, `ui`, `splash`, `spine` |
| [sim](fledge/sim.md) | `sim`, `physics`, `physis`, `mechanics`, `fluid`, `cloth`, `cables`, `destruction`, `vehicles`, `neural`, `toolkit`, `animation`, `scene`, `libraries`, `plugins` |
| [world](fledge/world.md) | `game`, `world`, `buildings`, `actor`, `character`, `gameplay`, `strategy`, `bots` |
| [water](fledge/water.md) | drawn water of `render` and `world` |
| [rays](fledge/rays.md) | movement, rays, probes, mirrors and shadows of `Renderer3D` |
| [caves](fledge/caves.md) | where bodies go in caves, loading, edits |
| [media](fledge/media.md) | `audio`, `voice`, `video`, `net`, `grpc`, `platform`, `xr` |
| [apps](fledge/apps.md) | Studio, the editor, MCP, `services`, `agent_bridge`, `playtest`, `tools` and the other `apps` |
| [clients](fledge/clients.md) | `apps/client`, `apps/actor`, `games`, `examples` and their Lua |

So that the work of two areas does not meet in one file, each area has its own:

- `engine/fledge/exports/<area>.fdg`: its `@export` functions. `nemi_fdg.fdg` only names these files; do not add functions there.
- `platform/cmake/fledge/<area>.cmake`: its tests, one line each: `nemi_fledge_test(name)`. CMake finds the `.cpp` files of `engine/fledge`
  and `engine/*/fledge` itself.
- `docs/fledge/<area>.md`: its table of parts, its measurements and its differences from the C++.
- `docs/features/fledge-<area>.json`: its manifest. `docs/agent-handoffs/fledge-<area>-<stage>.md`: its handoffs.

The files in `generated` belong to the core thread: it makes and pushes them before each build of the whole. The other threads do not push
them, so nobody waits for a merge of them. On the shared branch they can be older than the sources, so make them again after every merge:
`python3 tools/fledge/generate.py`.

### Bringing a part to the shared branch

Target `6.0.0` with `GENERATED=1 tools/fledge/land.sh 6.0.0`. The unported reference for progress is frozen at `dc60b7a993` so landing the port does not reset the counter. Earlier revisions still use their shared history with that reference.

A part goes there as soon as it is ready; nobody builds the whole engine for it.

1. The part gives the same as the old code: compare the two in a small program of the module, its C++ side and the old header.
2. Its own tests pass: `fledge test` of the module and `tests/fledge/NAME.cpp`.
3. `tools/fledge/land.sh` merges the shared branch, makes the generated files, checks the syntax of all generated C and of the C++ sides that
   the branch changed, and pushes the sources. If somebody pushed in between, it merges again. Never force a push there.
4. Every stage has a handoff of its own, `docs/agent-handoffs/fledge-AREA-NAME.md`, pushed in the same commit as the stage (rule of the owner, 2026-12-29): commits, files,
   results, what was not run, the next step. It and the report say that the whole was not built.

### No sides in C++ that will not stay

Rule of the owner (2026-12-29): no time goes into the C++ between Fledge and C++, as 6.0.0 is released only when all is Fledge.

- Write Fledge that Fledge calls. Make a side in C++ only if the branch does not build without it or old C++ cannot go otherwise,
  and then the plainest one: no tuning, no polish, no description of it.
- If the C++ that calls a module will move soon, bring the module without connecting it. A test of its own compares it with the old code
  and records the result (`fledge test`). The old C++ stays until its callers move, and goes with them.
- A module that works on a graphics device is tested without C++ in `tests/fledge/modules/NAME_test.fdg` with `pretended_gpu.fdg`: a device that draws
  nothing and keeps a sum of everything it is asked for. Compare once with the C++ on `tests/fledge/trace_device.h`, then record the sums
  (`strata_memory_test.fdg` is an example).
- List such a file in `docs/fledge/AREA.md` under the heading `## Ready, waits for its callers`, one in a line, so that nobody moves it again:
  ``- `engine/core/Name.h`: `name.fdg` ``. Who moves the last caller deletes the file and the line. The heading and the form
  matter: `tools/fledge/progress.py` reads them.
- The code must still do all that the old code did, and must be compared with it.

Only the core thread builds everything and runs all tests, again and again on the newest commit. A fault that it finds goes to the thread whose
part it is; that thread repairs it before its next part. The core thread repairs small ones itself.

Changes to a file of another area, to `Call.h`, `real.fdg`, the lock of the packages or the version of the compiler: tell the other
sessions first, as every one of them has to make the generated files again.

### Libraries of others

Decision of the owner (2026-12-29): libraries of others in C and C++ may stay in 6.0.0 behind a thin side, RmlUi too (menus and
interface of games). Box3D is the exception: it is written anew in Fledge, in a work of its own. What Fledge has as a package or in std
still replaces its library, as the table above says.

## Files

Keep Fledge sources and the text recordings in `tests/fledge/modules` on LF in every checkout. Raw strings include line endings, and the readers of the C++ recordings split on LF. Check with `python3 tests/fledge/source_lines.py` before generating C. [Build check](agent-handoffs/fledge-core-source-lines.md).

- `engine/fledge/nemi_fdg.fdg` is the root of the library. Every `@export` in it and in `exports` is a C function. Other modules sit
  next to it. `fledge.toml` and `fledge.lock` pin the packages.
- `engine/fledge/generated` holds the C that the compiler makes from it. It is committed, so building the engine needs
  no Fledge compiler. Do not edit it.
- That C is in units, one for each area: `nemi_fdg_<area>.c` has what the exports of `exports/<area>.fdg` need, `nemi_fdg_base.c` those of
  `nemi_fdg.fdg`, and `nemi_fdg.c` the state of the runtime that all share (`tools/fledge/units.py`). They are compiled side by side, and a change of one
  area changes and compiles only its own unit, and the small `nemi_fdg.c`. A change of a module that several areas use changes the units of them.
  Scripts that compile a few engine files by hand get all of it as one object from `tools/fledge/object.sh`.
- C++ code does not call the C functions. It uses a small header next to them, such as `engine/fledge/MeshReduce.h`,
  which checks the input, copies the results and frees the memory of the thread.
- A header or `.cpp` that includes something above the lowest tier lies in the folder that owns it: `engine/world/fledge/Rocks.h`,
  `engine/audio/fledge/Speech.cpp`. The `.fdg` files, the exports and `Call.h` stay in `engine/fledge`.
  `tools/layers/check_layers.py` finds files in the wrong place.
- The CMake target is `nemi_fledge` (`platform/cmake/Fledge.cmake`).
- Studio and the editor have a second library, `apps/editor/fledge` ([apps](fledge/apps.md#the-library-of-the-editor)).

After a change in a `.fdg` file:

```sh
cd engine/fledge && fledge fmt *.fdg exports/*.fdg && fledge test nemi_fdg.fdg
fledge test not_called.fdg                        # modules that no C++ code calls yet
cd ../.. && python3 tools/fledge/generate.py      # --check only compares
```

GitHub builds with warnings as errors, with GCC, Clang and MSVC. Do the same before a push: `cmake --preset linux-release
-DCMAKE_COMPILE_WARNING_AS_ERROR=ON`. Common faults of new parts: a name that nobody uses after the port, a list `{.a = 1}` without the last
fields of a struct of Fledge, `memcpy` into a type with constructors (cast to `void*`), `size_t(1) << 40` where `size_t` has 32 bits,
`__attribute__` in a test without `#ifdef __GNUC__`.

`engine/fledge/generated/VERSION` names the compiler that made the files. It is a commit of the branch `claude/engine-next` of
chromealex/fledge, which joins the pull requests that the port waits for (`git fetch origin claude/engine-next && git checkout COMMIT && cargo build --release`).
The script needs the same one; `--raise` goes to another, for all threads of the port at once.

## Objects with state

Exports keep no globals. An object that lives between calls (a device, a connection, a player) is a struct that a function value has
captured. An export makes the struct and gives that one function; C holds the function and calls it with an operation.

```
enum NetOp { QUEUE TAKE FLUSH }

fn open(out: fn(ptr, int), facts: ptr) -> fn(NetOp, long, long, ptr) -> long {
	let s = Channel { ... }
	return (op, x, y, p) => _call(s, op, x, y, p)
}
```

- **Memory.** What a call allocates goes when the next calls end, so the object needs memory of its own. Either its library is only for such
  objects and never resets its memory (`engine/gfx/fledge`, `engine/gfx/cpu/fledge`), or, in the common library, C gives each object
  one: `nemi_fdg_memory_new(bytes)`, `nemi_fdg_memory_use(m)` before each call, which gives what was in use before and is to be put back
  after it, and `nemi_fdg_memory_free(m)` at the end. All that the object made goes at once with the last one. Any thread may use a memory, one at a time. In C++ write a small guard class for `use`.
  Examples: `world_solids.fdg` with `engine/world/fledge/SpatialWorld.cpp`.
- **Who only looks** needs no `use`: an operation that stores nothing takes its temporary data from the memory of the calling thread, so any number
  of threads may ask at once while nobody changes the object.
- **An owner in Fledge** does the same with `rooms.fdg`: `rooms.room` is a memory, `rooms.inside` calls a function in it, `rooms.door` makes a door that a function of
  the owner answers in the memory of the owner, so a loop of the object that frees does not take what the owner keeps. Example: `effects.fdg` over `fx_show.fdg`.
- **Maps with a value struct in them** leave a little behind for each key that comes back. Keep such structs in a list with free rows (`spatial/cells`).
- **Nothing in an operation may be left over.** In such a memory temporary data stays until the end of the object. Keep buffers in the
  struct and use them again: `[T]` for numbers, `[u8]` for texts that change, a `[Struct]` of one item for what a function changes.
  Where an operation has to make temporary data, call it in a loop of one round, which frees what it made (about 15 ns):
  `var r: long = 0`, `for _ in 0..1 { r = _work(s, op) }`, `return r`.
- **What stops such a loop from freeing:** a call of a function value (also one that C gave), a new struct or array that is stored into the object,
  a `value struct` that is stored through a struct which holds older data. So ask C through a door (`engine/fledge/AskDoor.h`, `gpu.ask`, `gpu.data_at`),
  give an operation that makes things to keep a path of its own without the loop, and copy numbers into arrays that are there.
  Look at the generated C: the function with the loop must have `tn_mark`. No list should grow inside a loop over many items, or each
  round of that loop frees memory too: give the lists their room before it.
- **`delete`** an array, a map or a struct before another takes its place in the object, and buffers that grew large when they are empty again.
- **No arrays and texts in the operation.** Each `[T]` leaves 16 bytes in the memory of the object for each call, a `str` a whole copy of the text. Take `ptr` and a
  count, and inside of the loop that frees `gpu.bytes_at`, `gpu.floats_at`, `gpu.longs_at` (`ui_paint.fdg`, `flat_draw.fdg`).
- **Sizes instead of slices.** A slice of an array is a copy. Give functions the array with the first and the last index.
- **What C asks often** needs no call: the object writes it into a few numbers of C (`facts`), after the operations that change them.
- **Bytes** go in and out by `memcpy` as `extern fn _copy(to, from: ptr, n: long) = "memcpy"`; the address inside an array is
  `extern fn _at(a: [u8], from: long) -> ptr = "fdg_c_offset"`.
- **Calls of the system** are `extern fn` too. What exists on one platform only gets a library of its own for that platform.
- **Speed.** Entering a memory and going back costs a few nanoseconds, a call with it about 30 to 50. Put more into one operation rather than calling a tiny one often.
- **Check** that memory stays the same after some million operations, and that a new object gives the bytes of the old one.

The first one in the common library is a connection (messages in order, and snapshots of which the newest counts). On Linux with gcc, two sides and one
tick each: with nothing to say 0.065 microseconds instead of 0.160 with the old C++, a message of 60 bytes 0.33 instead of 0.35, 20,000 bytes 5.0 instead of 17.3. It lands with the
compiler that has Fledge 103.

### Functions of the system

A library that the system may not have, or that only one system has, needs no C++: `engine/system/fledge/native.fdg` looks for it while the program runs
and calls its functions with numbers and addresses (`tls_openssl.fdg`, `window_x11.fdg`). A struct of C is then an array of `long`, whose layout a test
holds against the header (`tests/fledge/tls_layout.cpp`). Take a result that is an `int` in C through `small`: the rest of it is undefined. Floats
and variadic functions cannot go this way.

## Systems

A system of the ECS moves as a whole: C++ hands it the columns of the World once, Fledge does all entities, and nothing crosses the border for
each of them. `engine/fledge/ecs.fdg` has `Entity`, `Living` and `Column[T]`; `engine/core/Columns.h` lends the arrays. The first one is the hierarchy
of a scene (`scene_tree.fdg`, `engine/sim/fledge/SceneTree.cpp`).

- **A column** is `slot` (the row of an index, -1 for none), `owner` (whose row it is) and `data`. They are the memory of the World itself, with
  copy-on-write snapshots and without. Leave out what the system does not need.
- **Read** with `world.readColumn<T>()`, **write** with `world.writeColumn<T>()`; both are null if no entity ever had one. Say which rows changed
  with `world.columnTouched<T>(rows)` after the call, or `pool->prepareParallelWrite()` before it if that is all of them (tracked changes then need
  `notifyComponentChange`). Without that a snapshot keeps the old rows.
- **A component of numbers only** goes as `[T]` with `T: real.Real`, `wide` numbers a row. **Any other plain component** is a `value struct` with the
  same fields, checked with `static_assert` on size and offsets: `[Weapon]` of any size is read and changed in place. Its fields stand largest first, as Fledge
  orders them; with [Fledge 116](https://github.com/chromealex/fledge/pull/116) `@c value struct` keeps the order of C++.
- **A component with a text or a vector in it** cannot go in place. Move what the system needs into plain components, or pass flat rows.
- **Nothing is added or removed inside.** The system gives a list of entities and what is to happen; C++ does it afterwards in that order. The order decides the
  order of rows, so take one that does not depend on history: by index.
- **State of its own** (an index, a queue) is a few `std::vector`s of plain rows in the C++ class, sized before the call.
- **Check** against the old C++ with random worlds, also with snapshots taken and restored in between, and compare the order of rows as well.

### A world in Fledge

`engine/fledge/ecs_world.fdg` is the World itself: entities, pools, what goes when an entity goes, snapshots that share pages. Write new and moved logic on it now;
do not wait for the World of C++ to go.

```
struct Town {
	w: ecs_world.World
	place: ecs_world.Pool[Place]
	crew: ecs_world.Pool[Crew]
	calls: Calls // a resource: one struct, not a pool
}

fn new_town() -> Town {
	let w = ecs_world.world()
	return Town { w: w, place: ecs_world.member(w), crew: ecs_world.member(w), calls: new_calls() }
}

fn step_crews(t: Town) {
	for r in 0..len(t.crew.data) {
		let e = t.crew.owner[r]
		let at = ecs_world.row(t.place, e)
		if at<0 { continue }
		...
	}
}
```

- **One struct holds the pools** that a module owns, each with its own type. There is no lookup by type. A module that is used in several games takes the
  pools it needs as parameters, not the whole struct.
- **A component** may be a struct with texts and lists here. A row is an index: do not keep one over anything that adds or removes components.
- **Order is part of the result.** Rows lie as in `engine/core/ECS.h`, so a loop over a pool visits entities in the same order as `world.each`. `each` of C++ does not visit
  what is added inside of it: take `len` before the loop.
- **After each system** comes `ecs_world.flush`. With snapshots on, say `ecs_world.changes(p, row)` before each change of a component.
- **While the entities still live in C++**, numbers cross in place (above). A module whose components have lists goes as an object with state: C++ gives what it has as one list of
  numbers, Fledge makes its structs of them, runs all its systems and gives the numbers back, and only the parts that differ are written into the World. So the border is
  crossed once for a tick and not once for a system. The game layer does it so.

## Numbers of the simulation

`Real` is `Fixed` in one numeric mode and a double in the other (docs/numeric-mode.md). `engine/fledge/real.fdg` has both, as
`Fix` and `Float` behind the interface `real.Real`, with the results of `engine/core/Fixed.h` to the bit. Write simulation
code once, for `[T: real.Real]`, and export a function for each of the two; the C++ header is a template that picks one
(`NavPath.h`). A plain struct of such numbers crosses to C in place if no statement changes a field of it and it has at
most 64 bytes.

## Platforms

For the [Apple language check](agent-handoffs/fledge-core-system-languages.md), keep CoreFoundation and the generated types in separate translation units. The platform supplies raw tags and `game_texts.tags` normalizes them.

GCC and Clang compile the generated C on every platform, with the compiler of the engine; for WebAssembly it gets
`-D__wasi__`, the form of the Fledge runtime without processes and signals, and `-mno-simd128 -fno-lto`,
as `setjmp` cannot call functions with vector parameters there. 32-bit ARM and x86 need Clang.

The compiler writes C for one size of a pointer. The script makes it for 64 and for 32 bits and joins the two: where they
differ, both are in the file behind `__SIZEOF_POINTER__`. Run the tests of a module in WebAssembly too.

MSVC cannot compile it. There CMake looks for a GCC or Clang of MinGW-w64 (`NEMI_FLEDGE_CC`), makes `nemi_fdg.dll` with
it and puts it next to every program of the build. A game made with MSVC ships that file. `-DNEMI_FLEDGE_DLL=ON` does
the same in a MinGW build.

GCC of MinGW has no variables of a thread of its own and asks a function of its library for each, which made every call into Fledge code cost
0.4 µs, and 0.8 with its memory given back. `engine/fledge/ThreadLocals.c` takes the place of that function: a call costs 62 ns, or 0.24 µs with
the memory given back. `nemi_fledge_add_c` adds it. The end of a thread, when `SmallMemory` lets go of its memory, comes from
`engine/fledge/ThreadEnd.h`, as a `thread_local` of C++ ends later than the DLL.

## Shaders

`engine/render/shaders/name.fdg` has the vertex and the fragment shader `vs_main` and `fs_main` of one program. After a change:

```sh
(cd engine/render/shaders && fledge fmt *.fdg) && (cd engine/compute/shaders && fledge fmt *.fdg)
python3 tools/fledge/shaders.py      # --check only compares
```

This writes `generated/name.h` with the GLSL and the MSL for a `gfx::ShaderDesc`. The GLSL also serves Vulkan and WebGPU, as
that of the other shaders does. The script gives each uniform and texture its slot (in the order in which the names appear) and
keeps the clip space of the engine. A shader for an LDR and an HDR target asks `colour.HDR`; both forms are in the header.

A file can have several programs. Each has a line `// shaders.py: program name = vertex fragment`, with `: feature_a feature_b` after it
where the program needs features, and its texts are in `nemi::render::file::name`.
Shaders of the scene give each parameter its slot with `@slot(n)`. The top of `tools/fledge/shaders.py` tells what else a line there can say.

Five things to know when a shader moves:

- After a `discard()` or in a loop that depends on the pixel, `sample` is an error. For textures without mip levels
  `sample_level(..., 0.0)` reads the same.
- A depth texture that is only read is a `texture2d` (its `.x`): GLSL ES cannot read a `depth2d` without comparing.
- The samplers are `highp`. Shaders with `mediump` ones gave slightly coarser colours (plane mirrors: up to 0.0005).
  A line `// shaders.py: medium 1 2` keeps `mediump` for the textures of these slots, as the colour of models does for its own textures.
- A local may not have the name of a texture that the function samples: Metal takes the local.
- A member of a struct that `only` switches off is gone in Metal too. Do not give the whole struct to a function that names such a member: give
  the members it needs.

A test asks `render::modelTexts(variant)` for the shader of a model, as the renderer does. `tests/render/ModelVariants.h` shows what a variant really
has (`chosen`) and whether each backend takes it (`compiles`).

`tools/fledge/metal_check.py` (test `fledge_metal_texts`) reads all Metal texts with clang and a stand-in for `<metal_stdlib>`, so names, types
and branches that do not fit show without a Mac. Run it after every change of a shader. It does not replace a run on a Mac.

Some shaders are made at run time, from the graphs that a person draws. The compiler of the graphs is C++ and writes GLSL and MSL;
what does not depend on the graph is Fledge, in one of two ways:

- A file with `// shaders.py: hole graph` calls the function `graph` of `graph_hole.fdg`. The generated text has only `/*graph*/` in
  that function, and `render::graph::fill` puts the statements of a graph there. They use its parameters by name.
- A kernel with a parameter `acceleration_structure` traces rays (`Kernel::rays`): Vulkan takes the scene at binding 17, Metal at buffer 11.
  A line `// shaders.py: textures table = ray_things.picture` says which function reads the table of all textures. `compute::withTextures`
  puts its size into the text.
- A file with `// shaders.py: functions` has no entry points. Its header has the text of its functions for both languages. The
  compiler of texture graphs writes a line such as `//use texture_patterns`, and `metalSource` or `materializedGlsl` puts the
  functions there.

### Compute shaders

`engine/compute/shaders/name.fdg` has `@compute(64)` functions. The same script writes `generated/name.h` with a function for each:
`fn pair_forces` in `polaris.fdg` is `compute::polaris::pairForces(exact)`, a `compute::Kernel` that `spatial::GpuKernelSet` takes.

- Storage buffers are bound from 0 in the order of the parameters, up to 8, and the one uniform block at 8.
- The numbers of the simulation are `number.Number` (`number.fdg`): with the feature `exact` they are those of `nemi::Fixed` to
  the bit, otherwise floats. The host packs them with `engine/compute/GpuReal.h`. A file that does not use them has no `exact`;
  one that begins with `// shaders.py: exact` is always exact.
- A struct with an array of fixed length cannot go to a function. Where functions need the uniforms, take them as
  `@uniform(N) c: [uvec4]` (`liqua.fdg`).
- Compare a new kernel with the one before it on random input, every word, in both modes, before you delete that one. The CTest
  `fledge_kernels_spirv` compiles all of them for Vulkan; the tests of each twin compare them with the CPU.
- **One random number in a statement of a test.** GCC and Clang work out the arguments of a call in opposite order, so `f(random(), random())` gives
  other sums with each. Tests from before this rule have a second sum for Clang, `BY_ORDER` of `tests/fledge/by_order.h`.
- **Test a kernel without C++.** A kernel is Fledge, so a test in Fledge calls it like any function. `tests/fledge/kernels/NAME.fdg`
  compares `engine/compute/shaders/NAME.fdg` with a package on the CPU and prints runs of it with `record.fdg`.
  `tools/fledge/kernel_tests.py NAME` runs it and writes `recorded/NAME.txt`. `nemi_compute_gpu_{metal,vulkan,gles}` repeat every
  recorded run on the GPU and compare the buffers (`tests/render/recorded_kernels.h`). A new kernel needs no host in C++ for this
  and no line in CMake. `circles.fdg` and `corridor.fdg` are examples.
- `atomic_add` and the like give the new value; GLSL and MSL give the old one. Only `atomic_exchange` gives the old one.
- WebGPU finds the translation of a shader by the hash of its GLSL: record its pack again (docs/webgpu.md).

The shaders need Fledge from its main, newer than its last release. `FLEDGE=<path>` names that compiler for `shaders.py`.

Fledge does not have, so these stay as they are for now:

- a C function that compiles a shader at run time, for the graphs of particles and materials (`engine/render`, `engine/fx`),
- HLSL for shader models before 6 (`engine/gfx/d3d`),
- draws encoded on the GPU in Metal, two kernels in `engine/gfx/metal/fledge/metal/gpu_icb.fdg` and `ordered.fdg`,
- addresses of buffers in shaders of Vulkan (`GL_EXT_buffer_reference`).

All four are being added to Fledge.

## Order

All of the engine moves before 6.0.0 comes out. What others are built on comes first; in brackets the C++ in thousands of lines
on 28 December 2026.

1. Geometry and other pure calculation: `spatial` (19), `geometry` (3), `libraries/modeling` (8), `bake` (3), `nav` (16).
2. `core` (5), `data` (1), `pack` (4), `i18n` (2), `markup` (2), `meta` (6).
3. Simulation: `sim` (6), `physis` (8), `physics` (3), `mechanics` (14), `fluid` (5), `cloth` (1), `destruction` (4), `neural` (6), `toolkit` (13).
4. The world and the game: `world` (61), `game` (68), `buildings` (14), `actor` (5), `roads` (6), `net` (20), `libraries/include` (52).
5. `animation` (9), `character` (17), `audio` (10), `video` (9), `voice` (2).
6. Shaders (48 in all), next to 1 to 5; then `gfx` (29), `render` (216), `fx` (35), `view` (51), `ui` (4).
7. `platform` (12), `xr` (5), `services` (3), then the programs and the editor: `apps` (168).

## Rules for a port

- Record what the C++ gives before you delete it, and keep the numbers in a test (`tests/fledge`). For the simplifier
  these are 16 meshes with the result of meshoptimizer, for the unwrap 12 with that of xatlas,
  for the fonts 5 files with the answers of stb_truetype, for the booleans 7 pairs of bodies,
  for bevels and halves 9 cases.
- Where the C++ has an error, the port need not repeat it; say so here. xatlas takes 0.0 and -0.0 as different places and
  leaves a cut there, the port joins them. Where two corners of a
  Voronoi cell lie at one angle, the C++ kept the order that the `std::sort` of the platform gave; the port keeps that in
  which they were found. The search for keys in UI markup gave up at a quote without a second one and so lost the keys after
  the last attribute; the port finds them. xatlas also gave other last bits with another C library; the port does not.
- Measure both. The simplifier in Fledge takes about 1.3 to 1.5 times as long as the C++ on Linux; it runs at import, not
  in a frame. The unwrap takes about 0.6 of the time of xatlas. A picture of a glyph takes 1.4 to 1.8 times as long as
  with stb_truetype, about 10 microseconds, once for each glyph and size. A short call costs 0.1 to 0.2 microseconds, so
  the UI keeps the distances of pairs of letters. A pattern with values takes 0.27 microseconds instead of 0.04, a line of Arabic as long as before. Booleans take about a ninth of the time of the C++ before, bevels about half as long. Code of the frame has to be as fast as what it replaces.
- Keep the licence of ported code in `engine/fledge/licenses` and in `third_party/notices.json`.
- The rules for GPU twins and SIMD ([architecture](agents/contracts/architecture-common.md)) hold for Fledge as for C++.

`GPU-TWIN: exempt` and `SIMD: exempt` for the simplifier, the triangle order and the unwrap: import-time work whose
results have to be the same to the bit on every platform; each step depends on the one before. For booleans, cells, bevels and halves: work
of the author, once for each model. For the fonts: reading of a file and a few hundred pixels for each glyph, once.
