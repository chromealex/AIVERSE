# Fledge in the engine: render

Code: `render`, `compute` and what is left of the shaders. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| [LUMA lamp conversion and GI pass admission](../agent-handoffs/fledge-render-lamp-presentation.md) | `lamp_sources.from_point`, `lamp_sources.indirect`, `gi_frames.pass_allowed` | `LumaWeaveLegacyBridge.h` and `GiPresentationPolicy.h` |
| [Capture of deformed shadow casters](../agent-handoffs/fledge-render-posed-capture.md) | `cast_roster.hear_posed` and `gi_movers` | `captureLumaRtDeformCasters` in the former LUMA header |
| [Sky and block light in resident chunks](../agent-handoffs/fledge-render-voxel-light.md) | `voxel_light.resident` and `piece` share the world’s block IDs and light bytes with the existing solver. | Native chunk addresses and light copies for Fledge worlds. The C++ callback still uses the same solver. |
| Hybrid lighting and signed distance field buffer layouts | `engine/compute/shaders/field_trace.fdg`, `engine/compute/shaders/mixed_rays.fdg` | [Six unused C++ declarations](../agent-handoffs/fledge-render-hybrid-layouts.md) |
| Wind on crowns near the camera, on distant cards and in a sampled wind field | [`crown_wind.fdg`](../../engine/render/shaders/crown_wind.fdg) | Restore the three graph calls in `TerraWeaveVertexWind.h` and verify [their emitted shaders](../agent-handoffs/fledge-render-crown-graphs.md) |
| Textures in blocks (ETC2, EAC, BC1 to BC5, BC7) and their files: KTX2, DDS, BLP with its JPEG | `texture_blocks.fdg`, `texture_files.fdg`, `texture_blp.fdg` | `engine/render/TextureCodec.cpp`, `ImageDds.cpp`, `ImageBlp.cpp` |
| Pictures packed in BC1, BC3, BC4 and BC5, smaller levels, DDS files of them | `texture_pack.fdg` | the code in `engine/render/TextureBcEncode.h` |
| Files of models: OBJ with its materials, PLY, STL, 3DS; tangents | `model_draft.fdg` (what a reader makes, shared calculations), `model_obj.fdg`, `model_ply.fdg`, `model_stl.fdg`, `model_3ds.fdg` | `engine/render/ModelObj.cpp`, `ModelPly.cpp`, `Model3ds.cpp`, `generateTangents` in `Model.cpp` |
| Files of models of games: VOX and VXL (cubes), MDX and MDL (Warcraft III), 3DO with GAF pictures (Total Annihilation), W3D (Generals) | `voxel_shape.fdg`, `model_vox.fdg`, `model_vxl.fdg`; `mdx_data.fdg`, `mdx_file.fdg`, `mdx_text.fdg`, `model_mdx.fdg`; `gaf.fdg`, `model_3do.fdg`; `w3d_file.fdg`, `model_w3d.fdg` | `engine/render/ModelVox.cpp`, `ModelMdx.cpp`, `ModelMdl.cpp`, `ModelMdxData.h`, `Model3do.cpp`, `ModelW3d.cpp` |
| Maps of Quake III, BSP, with their scripts | `model_bsp.fdg`, `bsp_scripts.fdg` | `engine/render/ModelBsp.cpp`, `BspShaderImages.h` |
| Collada, DAE | `model_dae.fdg`, `dae_data.fdg` (sources, materials), `dae_shape.fdg`, `dae_nodes.fdg`, `dae_motion.fdg`; `xml.fdg` | `engine/render/ModelDae.cpp` |
| glTF 2.0, .gltf and .glb | `model_gltf.fdg`, `gltf_data.fdg` (buffers, accessors), `gltf_looks.fdg` (pictures, materials), `gltf_shape.fdg`, `gltf_scene.fdg` | `engine/render/ModelGltf.cpp` |
| Graphs of textures of the material editor: reading and checking, functions and parameters, formulas, drawing without the graphics card, the shaders of whole graphs and of single places, which places are made together and where their values stand | `texture_graphs.fdg`, `texture_ops.fdg`, `texture_fields.fdg`, `texture_formulas.fdg`, `texture_images.fdg`, `texture_draw.fdg`, `texture_shaders.fdg`, `graph_plan.fdg`; fine structure: `macro_fields.fdg` and `engine/render/shaders/macro_morph.fdg` | the code in `engine/render/graph/TextureGraph{,Gpu,KernelSource,CustomCompute,MacroSurface,Liveness,Fusion,DagLowering,PassSchedule,Incremental,OutputReuse}.h` |
| Shader graphs of materials, particles and the finished picture: checks, the text of every node for GLSL and Metal, sums that an author writes, a graph put into a shader of particles | `shader_graph.fdg`, `shader_nodes.fdg`, `shader_sums.fdg` | `ShaderGraphNodes.h`, `ShaderGraphExpression.h`, the code in `ShaderGraph.cpp` |
| Rays through the relief that such a graph makes: its steps, heights and how sure they are, one ray and two of different frames, how it goes over into the picture of heights, its lines for `macro_trace.fdg` | `relief_graph.fdg` | the code in `MacroSurfaceRayProgram.h`, `MacroSurfaceRayReintersection.h`, `MacroSurfaceRayText.h`, `MacroSurfaceRayTransition.h`, `MacroSurfaceGraphMetric.h` |
| The same rays from one frame to the next: whether a matrix only turns and moves, the relief a pixel showed and shows, pieces and clusters of up to 128 triangles with a tree of boxes, which pixels are asked again, how many may be asked and drawn | `relief_history.fdg`, `relief_pieces.fdg`, `relief_pixels.fdg`, `relief_budget.fdg` | the code in `MacroRigidMotion.h`, `MacroTemporalReceivers.h`, `MacroSurfaceRay{History,PlanarModel,PlanarReplay,PlanarResolve,PlanarSchedule,ClusterIndices,RasterBudget,TriangleReplay,TriangleResolve,TriangleLargeBudget,TriangleLargeResolve,VirtualBvh,VirtualPage,StrataProof}.h` |
| The lamps of a frame: which are shaded for each pixel, squares of the others in a map, glows, beams, dark spots under things, the block for the shaders; rooms that do not see the sky | `lamp_frame.fdg` | the code in `Lights.cpp`, `Lights.h`, `InteriorVolumes.h` |
| Lamps on the graphics card: shaders and buffers, the map of the ground, targets for the spot and for what water mirrors, glows, the grid of still lamps | `lamp_draw.fdg` | the code in `Lights.cpp` |
| Light worked out when a scene loads: rays through its triangles, light maps of lamps, probes for sun, sky and up to four bounces, the grid of lamps and its file, how open the corners of a mesh are and that file | `lit_scene.fdg`, `lit_probes.fdg`, `lamp_grid.fdg`, `mesh_open.fdg`; the tree is `ray_tree.fdg` | the code in `StaticPointShadows.h`, `ProbeEnvironment.h`, `ProbeTransport.h`, `StaticPointBounce.h`, `StaticLightGrid.h`, `LightGridCache.h`, `MeshOcclusion.h`, `MeshOcclusionCache.h`; `engine/spatial/SphereCellBins.h` |
| Light that comes back from walls while it changes: which probes are worked out next, their rays, the lamps, sky and walls they see, what a point gets, moving the grid; trees of boxes for such rays, over pieces of a world and for the card, their checks, places of the pieces and what of it changed | `gi_lattice.fdg`, `gi_bounce.fdg`, `gi_tree.fdg`, `gi_pages.fdg` | the code in `GiUpdateScheduler.h`, `GiAttention.h`, `GiCpuTraceBudget.h`, `GiEnvironmentLight.h`, `GiWorldDirtyAccumulator.h`, `GiDynamicProbeReference.h`, `GiDynamicSampling.h`, `GiLightingComposition.h`, `GiTraceGeometry.h`, `GiChunkedGeometry.h`, `GiGpu{Bvh,BvhValidator,CasterRefitTopology,ChunkBvhCache,PagedBvhArena,ResidencyPlanner,SparsePatch}.h` |
| Lamps of LumaWeave: how much work a view may be, the pace of a card, what lamps give a place, rows for the card, which ones a small device keeps; lamps that move by the time | `luma_lights.fdg`, `moving_lamps.fdg`; their grid is `lamp_cells.fdg` | the code in `LumaWeave{Quality,AdaptiveBudget,DirectReference,GpuPacket,MobileFallback}.h`, `LumaLightChoreography.h` |
| Pictures drawn from a description, their noise and cells | `texture_gen.fdg` | the code in `engine/render/TextureGen.cpp` |
| The relief of a surface from its map of normals | `macro_relief.fdg` | the code in `engine/render/MacroNormal.cpp` |
| What a material says about MACRO: presets, reading, limits | `macro_profile.fdg` | `MacroMaterial.h`, `MacroMaterialAuthoring.h`, `MacroMaterialBlock.h` |
| Which grains of MACRO a view draws | `macro_plan.fdg` | the code in `engine/render/Macro.cpp` |
| Relief and grains of MACRO | `macro_surface.fdg` | the code in `engine/render/MacroSurface.cpp` |
| Colours of MACRO grains | `macro_look.fdg` | the code in `engine/render/MacroAppearance.cpp` |
| Points on a MACRO grain | `macro_points.fdg` | the code in `engine/render/MacroVirtualPoints.cpp` |
| MACRO on a picture of the screen | `macro_screen.fdg` | the code in `engine/render/MacroScreen.cpp` |
| Rays to the grains, the heights and the plates of MACRO without the graphics card, and how they shine | `grain_shapes.fdg`, `grain_rays.fdg`, `relief_rays.fdg`, `macro_optics.fdg`; the crystals are those of `engine/render/shaders/crystal.fdg` | the code in `MacroAnalytic.h`, `MacroMicroShadow.h`, `MacroReliefRay.h`, `MacroComposite.h`, `MacroCrystal.h`, `MacroRay*Visibility.h`, `Macro*ReliefRay.h`, `MacroAppearanceShared.h`, `MacroMicrofacet.h`, `MacroMicroOptics.h`, `MacroCoating.h` |
| What is chosen for a frame: the quality of a slow device, the lens of close views, squares of the screen for MACRO, lamps and their cells, rooms with mirrors | `quality_steps.fdg`, `lens_focus.fdg`, `screen_tiles.fdg`, `lamp_cells.fdg`, `mirror_rooms.fdg` | the code in `QualityGovernor.cpp`, `MacroFocus.h`, `MacroScreenTiles.h`, `MacroAdaptiveReplay.h`, `MacroReplayFairness.h`, `MacroScreenResolve.h`, `LumaWeaveLights.h`, `LumaWeaveClusters.h`, `ReflectionProbes.h` |
| Movements of a camera: behind a character, on a boom, on rails, around a planet, shaking, by mouse, for two eyes | `camera_ground.fdg`, `camera_boom.fdg`, `camera_rail.fdg`, `camera_planet.fdg`, `camera_lens.fdg`, `camera_rig.fdg` | the code in `Camera*.h` of `engine/render` and in `Camera.h`, `ThirdPersonCamera.h` of `engine/gameplay` |
| Shadow maps in pages, for the sun and for lamps: which pages a picture reads, which are drawn again, the filter | `shadow_pages.fdg`, `shadow_wishes.fdg`, `sun_shadow.fdg`, `lamp_shadow.fdg` | the code in `SunShadow*.h`, `SunVirtualShadows.h`, `VirtualShadow*.h` |
| Who owns pages of shadows: the atlas and its table, the space of the sun, casters of a frame, pages of the sun and of lamps | `shadow_owner.fdg`, `sun_space.fdg`, `shadow_draws.fdg`, `sun_pages.fdg`, `lamp_pages.fdg`, `page_rows.fdg` | the headers under "Ready, waits for its callers" |
| What a picture asks for: pages for its receivers, joined views, numbers for shaders; shadows of the sun for scenes with their own shaders | `shadow_asks.fdg`, `shadow_sampling.fdg`, `scene_shadows.fdg` | the headers under "Ready, waits for its callers" |
| Pages of shadows on the graphics card: the atlas, its table, the passes that draw pages | `shadow_atlas.fdg` | the code in `VirtualShadowDepthAtlas.h` |
| The draw that asks which pages the picture needs | `shadow_seek.fdg` | the code in `SunShadowReceiverFeedback.h`, `VirtualShadowLocalFeedback.h` |
| Pages of the sun for scenes with their own shaders: regions, copies, the atlas of what stays | `shadow_tiles.fdg` | the code in `SunVirtualShadows.h` |
| Trees of boxes for shadows in corners (LUMA) that the graphics card builds: work of the kernels, room for sorting, how good trees stay, one tree of a scene, trees of its parts with one above them | `ao_build.fdg`, `ao_scratch.fdg`, `ao_meshes.fdg`, `ao_regions.fdg` | the code in `LumaWeaveHybridAo{GpuBuild,GpuMorton,AlphaGather,RegionalArena,InstanceBuild,Quality,MortonScratch,GpuGeometryOwner,RegionalOwner}.h` |
| Pictures with shadows in corners (LUMA): the passes from the depth to the light of the scene, room for rays, what earlier pictures showed, trees of the processor on the card | `ao_passes.fdg`, `ao_frames.fdg`, `ao_steady.fdg`, `ao_ring.fdg` | the code in `LumaWeaveHybridAo{Receivers,Rays,Weighted,SoftwareTrace,SoftwareOwner,Temporal,PoseHistoryBounds,RigidMotion,Composite,GeometryRing}.h`, `LumaWeaveHybridSdfBvhUpload.h` |
| Shadows in corners with ray tracing hardware (LUMA): copies of the models for the card, trees of the card, checks of its answers, whether it is worth it | `ao_hardware.fdg`, `ao_ahead.fdg` | the code in `LumaWeaveHybridAoNative{OpaquePlan,OpaqueValidity,OpaqueOwner,OpaqueValidation,Assist,AssistAdaptive,Diagnostic}.h` |
| Rays along the screen for reflections, light around and small shadows (LUMA hybrid); rays with several sources of answers; shadows in corners with ray tracing hardware alone | `mixed_screen.fdg`, `mixed_rays.fdg` | the code in `LumaWeaveHybrid{DepthDispatch,DepthPass,DepthResources,AtlasPack,StreamingDepth,FusedDispatch,Resolve,Composite,CompositeBridge,ViewRuntime,PipelineOwner,Coordinator}.h` and `LumaWeaveHybrid{BackendPolicy,LightingDispatch,EvidenceFusion,EvidenceConvert,MaterialQuery,NativeQuery,NativeBatch,NativeRuntime,NativeAoFrame,TraceFrame,AoRuntime,AoOwner}.h` |
| Shadows in corners for a whole scene: what they may cost, the things that are drawn as a scene for rays, where their triangles come from | `ao_policy.fdg`, `ao_capture.fdg`, `ao_sources.fdg` | the code in `HybridAoScenePolicy.h`, `HybridAoReceiverRegion.h`, `HybridAoReactiveHistory.h`, `LumaWeaveHybridAo{RendererCapture,GpuSources,GeometryCooker,SoftwarePublication}.h` |
| Direct light of lamps on the whole screen, its trees of triangles, the packet with the maps of lamps, pictures that wait | `luma_screen.fdg`, `luma_send.fdg`, `shadow_packet.fdg` | the code in `LumaWeaveScreenMetal.h`, `LumaWeavePagedGeometryUpload.h`, `LumaWeaveShadowGpu{Packet,Upload}.h`, `LumaWeaveShadowDiagnostics.h`, `LumaWeaveTextureRetirement.h` |
| The light of LUMA in the finished picture: which view it may light, how fine, the pictures of materials and sides, the pass that adds it | `luma_layer.fdg`, `luma_owner.fdg` | the direct light half of `LumaWeavePostProcess.h`; moved, waits for the switch |
| Shadows in corners for a view: what is asked, trees for the rays, who traces, pictures of before, the pass that adds them; light of mixed rays | `ao_layer.fdg`, `ao_owners.fdg`, `ao_scene.fdg` | the other half of `LumaWeavePostProcess.h` with the state that the C++ around the `ao_*` files holds; moved, waits for the switch |
| Who owns the light of LUMA: the block of the map, its lamps, triangles that move, mixed rays, probes; its place among the passes of a view | `luma_host.fdg`, `luma_view.fdg` | `LumaHost.h`, `LumaWeaveHybridHost.h`, `VirtualShadowHostSettings.h`; moved, waits for the switch |
| How a scene is lit: its settings with their usual values, light from walls, lamps and shadows in corners for a program with a window, and what is told about them | `lighting_settings.fdg`, `lighting_host.fdg`, `ao_host.fdg` | `RenderLightingSettings.h`, `RenderLightingRuntime.h`, `HybridAoSceneHost.h`; moved, waits for the switch |
| What throws shadows for rays of LUMA: draws as the card draws them, bent or swaying, with holes, grains and relief; the list of all of it for one submission; who owns what of a scene | `cast_draw.fdg`, `cast_holes.fdg`, `cast_roster.fdg`, `cast_owners.fdg` | `LumaMixedCasterRoster.h`, `LumaMixedSceneOwners.h`, `LumaModelDrawCasterSource.h`, `LumaRigidModelCasterSource.h`, `ModelChecked*.h`, `ModelCpuPosePrimitive.h`; moved, waits for the switch |
| What throws shadows: the casters of a frame and what changed among them, the leaves of STRATA models that a page draws | `shadow_casters.fdg`, `shadow_leaves.fdg` | the code in `SunShadowCasterPages.h`, `SunShadowStrataLeaves.h`, `VirtualShadowLocalCasterPages.h`, `VirtualShadowLocalRaster.h` |
| PRISMA, the effects over a finished picture: the list of effects and ready looks, settings of a game and a map, what effects cost, zones around the camera, the order of passes and shared pictures | `post_effects.fdg`, `post_styles.fdg`, `post_settings.fdg`, `post_cost.fdg`, `post_volumes.fdg`, `frame_plan.fdg` | the code of `PrismaData.cpp`, `PrismaVolumeData.cpp`, `PrismaVolumes.h`, `PrismaRenderGraph.h`, `PrismaStylePresets.h` |
| PRISMA, the numbers of a frame: scale of the scene by the time of the GPU, water on the lens and over the camera, shafts of the sun, everything the last pass gives its shader, the chain of passes from the glow to the shafts, measuring the light, and the numbers of shaded corners, reflections, movement, shutter, focus, frames brought together, SMAA and FSR; the size of the scene, the memory a view may have, the shifts of its frames | `post_frame.fdg`, `post_chain.fdg`, `post_passes.fdg`, `post_view.fdg` | the same code of `Prisma.cpp`, `PrismaAdaptiveResolution.h`, `PrismaLensWater.h` |
| The passes of models: the maps of the shadow of the sun, how long the steps of a pass take, the order of drawing and which models of one page of memory go together, whether indirect commands pay off | `sun_fit.fdg`, `stage_times.fdg`, `draw_order.fdg`, `batch_choice.fdg` | the same code of `Renderer3DShadows.cpp`, `Renderer3DCpuBatches.cpp`, `Renderer3DModelPass.cpp`, `StaticCrossModelBatchPolicy.h`, `AutoCpuBatchPolicy.h`, `CpuMdiAdaptivePolicy.h` |
| Rays: the pass of reflections, taking the noise out of them, buffers with the vertices of models that bend | `ray_mirror.fdg`, `ray_smooth.fdg`, `ray_pose.fdg` | the same code of `RtReflections.cpp`, `RtDenoise.cpp`, `RtDeform.cpp`, `RtDeformVisibilityValidation.h` |
| Draws whose arguments the graphics card writes, what hides them behind others, which things of a scene are seen; memory of the card that an owner has, things that wait until the card is done | `draw_commands.fdg`, `draw_hiding.fdg`, `depth_chain.fdg`, `gpu_owned.fdg` | the code of `GpuSceneDrawCommands.h`, `GpuTwoPassOcclusion.h`, `GpuSceneCulling.h`, `GpuOwnedMemory.h`, `GpuResourceRetirement.h` |
| Light inside of materials: presets, reading, rows for the shader | `subsurface.fdg` | the code in `engine/render/Subsurface.h` |
| Clusters and levels of detail of STRATA and the check of their edges | `strata.fdg` | the code in `engine/render/StrataBuilder.cpp`, `StrataSeamTopology.cpp` |
| Poses, clips, layers of an animator, motions by rule, legs that reach a place, the baked table | `pose.fdg`, `pose_play.fdg`, `pose_rules.fdg` | the code in `engine/render/Animation.cpp` |
| Motion matching: settings, rows of numbers, the search | `pose_search.fdg` | the code in `engine/render/AnimationMotion.cpp` |
| Rigs: their settings, moves of bones, bodies that reach, feet and capsules that touch, walking on surfaces | `rig_settings.fdg`, `pose_rig.fdg`, `reach_body.fdg`, `touch.fdg`, `surface_walk.fdg` | the code in `engine/render/AnimationRig.cpp`, `FullBodyIK.cpp`, `AnimationContacts.cpp`, `SurfaceLocomotion.cpp` |
| Controllers: layers of states, ways between them, mixes of clips | `controller_settings.fdg`, `controller.fdg` | the code in `engine/render/AnimationController.cpp` |
| Graphs of poses: their settings, clocks of clips, what clips tell, transitions, mixes | `graph_settings.fdg`, `graph.fdg`, `pose.fdg` | the reader and the calculations in `engine/render/AnimationGraph.cpp` |
| Scans made of soft points: PLY, .splat, .spz, .aspl, glTF; writing .aspl; the order and the chunks for the shader; cutting and turning a scan | `ply.fdg`, `splat_files.fdg`, `splat_aspl.fdg`, `splat_gltf.fdg`, `splat_cloud.fdg`, `splat_scan.fdg` | `SplatSpz.cpp`, `SplatAspl.cpp`, `SplatGltf.cpp` and the code in `SplatImport.cpp`, `SplatChunks.h`, `SplatConvert.h` of `engine/render/splat` |
| Scans as a camera sees them, the picture of a scan for Studio, its solid ground and its light | `splat_view.fdg`, `splat_picture.fdg`, `splat_ground.fdg` | the code in `SplatProject.h`, `SplatRender.h`, `SplatPreview.h`, `SplatProxy.h`, `SplatLight.h` |
| Borders between the parts of a model, for STRATA | `strata_seams.fdg` | the code in `engine/render/StrataSourceSeams.cpp` |
| Which clusters of STRATA are fine enough, and whether a tree is right | `strata_tree.fdg` | the code in `engine/render/StrataGeometry.h`, `StrataDiskPages.cpp`, `StrataIndexResidency.cpp` |
| Which pages of STRATA indices are in memory, and which go when others come | `strata_room.fdg` | the code in `engine/render/StrataIndexResidency.cpp`, `StrataIndexPages.cpp` |
| Boxes in a picture: outside of it, how many pixels an error is, behind other things | `screen_box.fdg` | the code in `engine/render/Geometry.cpp` |
| Groups of triangles of a model, each with a coarser form, and which of them to draw | `mesh_clusters.fdg` | the code in `engine/render/Geometry.cpp` and `Renderer3D::drawGeometryBatch` |
| Stones that a picture of ground shows, and where they stand | `picture_stones.fdg` | the code in `engine/render/PictureStones.cpp` |
| Places in the picture of baked light, two triangles to a square, and its file | `lightmap_uv.fdg` | the code in `engine/render/LightmapUv.cpp` |
| Parts of a model put together, coarser forms made while a game runs, and clips cut into pieces | `mesh_merge.fdg`, `pose_cut.fdg` | the code in `engine/render/ModelMerge.cpp`, `AutoLodRuntime.cpp`, `ModelClips.cpp` |
| Walks: files of captured motion (BVH), a walk that repeats out of one, a walk by rule, what a walk is worth, feet that stay where they stand | `motion_capture.fdg`, `walk_loop.fdg`, `walk_maker.fdg`, `walk_measure.fdg` | the code in `engine/render/BvhWalkCycle.h`, `BvhWalkRetarget.h`, `WalkCycleGenerator.h`, `WalkLoopQuality.h` |
| Parts of models that sway in the wind: curves, tables for the graphics card, which vertex hangs on what, their files | `wind_rig.fdg`, `wind_settings.fdg` | the code in `engine/render/WindRig.h`, `WindRigModel.h` |
| Pictures and cards that stand for models and trees far away | `model_cards.fdg` | the code in `engine/render/StaticImpostorLod.h`, `ImpostorMaskBounds.h`, `TerraWeaveImpostorAtlas.h`, `TerraWeaveArborBillboard.h` |
| The ground and the forests near the horizon: cut where the ground is loaded, sewn to it, and what of them changed | `far_ground.fdg`, `far_updates.fdg` | the code in `engine/render/TerraWeaveHorizonModel.h`, `TerraWeaveHorizonClip.h`, `TerraWeaveHorizonGpuPatch.h`, `TerraWeaveHorizonVertexPatch.h`, `TerraWeaveHorizonWindPatch.h`, `TerraWeaveHorizonWindCompression.h` |
| The ground clipmap: squares around the eye, pages of heights, which tiles the squares may draw, their triangles for the light | `ground_rings.fdg`, `ground_heights.fdg`, `ground_cover.fdg` | the code in `engine/render/GeometryClipmap.h`, `GeometryClipmapBlocks.h`, `GeometryClipmapDrawData.h`, `GeometryClipmapHeightCache.h`, `GeometryClipmapBakedMorph.h`, `GeometryClipmapCoverage.h`, `GeometryClipmapSeamTransition.h`, `GeometryClipmapMaskedCoverage.h`, `GeometryClipmapOccluderTriangles.h`, `ConservativeClipAabb.h` |
| Files of STRATA models that are ready to use (`.stratack`) | `strata_cook.fdg` | the code in `engine/render/StrataCooked.cpp` |
| Archives of STRATA pages (`.strataidx`) | `strata_pages.fdg` | the format in `engine/render/StrataDiskPages.cpp` |
| Triangles, leaves and relief that throw shadows, as rows for the card; rays through trees of them that see holes of leaves | `cast_rows.fdg` with `gi_tree.fdg` | the code in `LumaGpuAlphaPacket.h`, `LumaGpuReliefPacket.h`, `GiCpuAlphaVisibility.h`, `MacroUploadedRelief.h` |
| The same grids on the card: pictures of their light, moving them, the light at points of a picture, which views have which | `probe_rooms.fdg` | `LumaWeaveDdgi{*Dispatch,*Resources,*Runtime,Metadata,ViewRegistry,Host,PbrResolve,CascadeCompose}.h`; moved, waits for the switch |
| Grids of light probes around the eye: their levels, places in the picture, moving, rays of a frame, the budget, which views have one | `probe_grids.fdg` | the code in `LumaWeaveDdgi{Volume,Atlas,Cascades,Scroll,Rays,AdaptiveBudget,IrradianceDispatch,Metadata,ViewRegistry}.h` |
| Dark corners from the shapes themselves: the least and the most that a picture of leaves covers, its pages and names; sizes of the pictures of depth and of the answers | `ao_covers.fdg`, `mixed_plan.fdg` | the code in `ModelAlphaCoverage.h`, `ModelAlphaSpatialCoverage.h`, `LumaWeaveHybridAo{AlphaAbi,AlphaRegistry,InstanceAbi}.h`, `LumaWeaveHybrid{Atlas,CompactAtlas,DepthScratch,Resolution,ResolutionGovernor}.h` |
| What things need of MACRO on the screen: their rectangle, how large a point is, which parts of a material show; how many grains a camera sees | `screen_needs.fdg`, `grain_count.fdg` | the code in `MacroScreenDemand.h`, `MacroProjectedDetail.h`, `MacroFrustumEstimate.h` |
| Files with measured light (`.hdr`, `.exr`), numbers of 16 bits, writing `.exr` | `radiance.fdg`, `exr.fdg` | the code in `HdrTexture.h`, `ExrTexture.h`, `CameraExr.h` |
| The light of a picture of the sky for smooth, rough and dull surfaces, and how much a surface throws back | `sky_bands.fdg`; its twin for the card is `engine/compute/shaders/sky_light.fdg` | the code in `EnvironmentIbl.h` |
| Flat mirrors: the view through them, what of them is on the screen, their settings | `flat_mirror.fdg` | the code in `PlanarMirror.h` |
| Cameras of a scene: in which order they draw and what each shares, views of a cube, a mirror and the eyes, history, joining their pictures, reading their settings | `camera_order.fdg`, `camera_views.fdg`, `camera_blocks.fdg` | the code in `CameraRenderScheduler.h`, `CameraCaptureGraph.h`, `CameraCaptureViews.h`, `CameraXrViews.h`, `CameraTemporalPolicy.h`, `CameraCompositor.h`, `CameraHdrResolve.h`, `CameraFrameRecorder.h`, `CameraBehavior.h`, `CameraShoulder.h`, `engine/data/CameraPresets.h` |
| The sky, regions of fog and the weather that is drawn: settings, their blocks for the shaders, fog at a place | `air_sky.fdg`, `fog_regions.fdg`, `drawn_weather.fdg`, `seen_frame.fdg` | the code in `PhysicalSky.cpp`, `LocalFog.cpp`, `WeatherVolumes.cpp` |
| Solids and a mannequin made by rule, plants and ground that feet press down | `body_shapes.fdg`, `mannequin.fdg`, `ground_tread.fdg`, `tread_roots.fdg` | the code in `ProceduralMesh.h`, `ProceduralHumanoid.h`, `GroundTread.h`, `GroundTreadModel.h` |
| Meshes put together from boxes, balls and cylinders; the skins of matter that melts, soft ground and soft bodies | `mesh_shapes.fdg`, `matter_skins.fdg` | the code in `MeshBuilder.cpp`, `HeatSurface.h`, `GroundSurface.h` |
| Boxes around figures that move, for the shadows of the sun | `skin_covers.fdg` | the code in `SunShadowSkinSource.h`, `SunShadowBakedSource.h` |
| Where vertices are under wind, joints and faces, for shadows and light without the graphics card | `moved_vertices.fdg` | the code in `ModelCpuPosePrimitive.h`, `ModelCanonicalVertexMotion.h`, `ModelCheckedPackedWindRig.h`, `SunShadowWindPose.h`, `SunShadowImpostorSource.h`, `LumaRigidModelCasterSource.h`, `GiModelGeometry.h` |
| Which pictures of a model are made smaller for a device; what of a model is under the mouse | `texture_budget.fdg`, `picked_model.fdg` | the code in `ModelTextureBudget.h`, `ModelSurfacePicking.h` |
| Scenes of many still models: groups of them, one simple model for each group, what is far enough for it, how many triangles a frame may have | `scene_groups.fdg` | the code in `GeometryScene.cpp` |
| Sprites of 2D games: corners, order, groups for one call of the card, sides that cast shadows | `sprite_rows.fdg` | the code in `SpriteBatch.cpp` |
| Sprites on the graphics card: shaders, pipelines and buffers, the draws of a frame, of ground, shadows and puddles | `sprite_draw.fdg` | the code in `SpriteBatch.cpp` |
| Tables that a ray reads where it hits: pictures, materials and things, and what of them the card gets again | `ray_tables.fdg`, a state with a memory of its own | the code in `RtMaterials.h`, `RtMaterials.cpp` |
| The scene that rays run through: which things are in it, a structure for each shape, what is built, moved or packed in a frame | `ray_scene.fdg`, a state with a memory of its own; it asks the card through a door (`gpu.c`) | the code in `RtScene.cpp` |
| Which lamps have maps of shadows, how their maps are read, lamps of a surface with their maps | `lamp_choice.fdg` | the code in `VirtualShadowLightRegistry.h`, `VirtualShadowLocalSampling.h`, `VirtualShadowSurfaceLights.h` |
| Free pieces of the buffers for dark corners, how their trees are joined, boxes where something moved | `ao_ranges.fdg` | the code in `LumaWeaveHybridAoRegionalArena.h`, `HybridAoReactiveHistory.h`, `LumaWeaveHybridAoInstanceBuild.h` |
| The cheapest way to draw ground under the shadows of the sun, by measured pictures; which pass draws which shape | `sun_costs.fdg` | the code in `SunVsmResidentCostPolicy.h`, `SunVsmResidentRasterPolicy.h` |
| Whether two materials look the same to the card, so that things with them go in one call | `material_match.fdg` | the code in `GpuMaterialState.h` |
| Models that share buffers of the card: places, pieces that are used again, which models may | `pool_page.fdg` | the code in `GlobalGeometryPool.cpp`, `GeometryPoolEligibility.h` |
| What throws the shadow of the sun: the box of all, ground with levels, the list of figures; how a thing gets into the rays | `sun_sources.fdg` | the code in `SunShadow{Projection,RigidPose,TerrainSource,ActorSource}.h`, `LumaCasterDrawRoute.h` |
| Draws that MACRO and its rays repeat: numbers of surfaces, whether a draw is good, its price | `selected_draws.fdg` | the code in `MacroSelectedCommands.h`, `MacroTileReplay.h` |
| Passes that draw the ground: variants of the shaders, what a draw may be, its blocks, key of a still ground | `land_passes.fdg` | the code in `GeometryClipmapGpuRenderer.h` and `GeometryClipmapTemporalHistory.h`; memory and handles are in `GeometryClipmapGpuRenderer.cpp` |
| A triangle of the ground on the screen, vertices of a seam | `ground_triangle.fdg` | the code in `GeometryClipmapSurfaceSource.h` |
| Pictures of models on the way to the card: as blocks, unpacked, smaller, with copies that keep holes of leaves; which pictures are kept for clicks and rays; faces in one texture; settings beside a model; heads of KTX2 files | `image_upload.fdg`, `model_upload.fdg`, `model_batching.fdg`, `ktx2_check.fdg` | the code in `Model.cpp`, `AlphaCoverageMips.h`, `Ktx2Transcode.h`, `ModelImageUploadTransaction.h`; `MaterialTechniqueData.h` |
| What a model needs before it is drawn: the order of its nodes, boxes, names of clips, tables for the graphics card | `model_rows.fdg` | the code in `Model.cpp`, `ModelMerge.cpp` |
| How far the nearest triangle of a scene is, for software shadows of corners: a tree that moves with its triangles, packed for the card | `distance_tree.fdg` | the code in `engine/render/LumaWeaveHybridSdfBvh.h`, `LumaWeaveHybridSdfBvhController.h`, `LumaWeaveHybridSdfBvhCompose.h` |
| The programs of LUMA and of shadows in corners that a card gets; a picture of what a scene shows to rays, kept on the processor; clusters as shadow casters; lamps for LUMA and for bounced light; pages of leaves with holes | `luma_kernels.fdg`, `cast_seen.fdg`, `cast_strata.fdg`, `lamp_sources.fdg`, `ao_pages.fdg` | the `create*` functions of `LumaWeave*.h`, the code in `LumaCpuAlphaDrawCapture.h`, `LumaStrataCasterSource.h`, `LumaWeaveLegacyBridge.h`, `ModelAlphaCoverage.h`, `LumaWeaveHybridAo{AlphaRegistry,AutoAlphaAtlas}.h` |
| Points of lit surfaces in a table of cells for the card; what an answer of the ray tracing of the card proves | `surface_table.fdg`, `card_hits.fdg` | `LumaWeaveDdgiSpatial{Index,Materials}.h`, `LumaWeaveHybridNativeEvidence.h` |
| Distances to surfaces for LumaWeave without the graphics card: edits cut into solids, terrain and planets, bricks and which of them are in memory, bricks made from a model | `distance_volume.fdg`, `distance_ground.fdg`, `distance_bricks.fdg`, `distance_surface.fdg` | 88 headers `LumaWeave{Sdf*,HybridSdf*,SparseSdf}.h` |
| Light probes of LumaWeave: the grids, which probe is next, how many rays, lamps near a point, points on surfaces | `probes.fdg`, `lamp_light.fdg` | headers `LumaWeaveDdgi*.h`, `LumaWeaveHybrid{Probe*,Radiance*,RayBudget,TracePolicy,SurfaceAttribution}.h` |
| Rays through the depth of a picture; two copies of a thing on the graphics card, one read and one written; which pages of a texture rays need | `screen_trace.fdg`, `double_buffer.fdg`, `page_wishes.fdg` | `LumaWeave{DepthPyramid,ScreenTrace}.h`, `LumaWeaveHybrid{HistoryRegistry,Vt*}.h` and others |

## Distances, probes and lamps of LumaWeave

No part of the engine called the C++ of these nine modules: its shaders and their hosts were made in stages and never connected. The shaders
moved earlier (`field_*`, `mixed_*`, `probe_*` in `engine/compute/shaders`). The modules have no C++ header either: the renderer in Fledge
calls them when it is there. They are not in the C library; `fledge test not_called.fdg` runs their tests.

The C++ also had about 80 small headers that only bound buffers to these shaders. They are gone without a new text: slots 0 to 7 are the
buffers of a program in their order and slot 8 is its block of numbers.

Different from the C++:

- A brick, an edit or a page that cannot be used gives no value; the C++ had a flag for each case.
- The file of a proof has 112 bytes and version 2: the number of samples is not in it.
- Lamps are sorted into cells up to 524 288 cells from the origin, the C++ went twice as far. A lamp beyond counts everywhere.
- `distance_surface.nearest` walks through the tree of the package `spatial/bvh` itself. A search by a distance of the caller belongs into the package.

Milliseconds of C++ and of Fledge (Linux container, x64, other work on the machine), with sums that are equal to 9 digits: 64 bricks of 11^3
points from 9800 triangles 384 / 304, their tree 3.1 / 11; 2000 questions to 2000 edits 2.98 / 2.06;
20 000 rays through a picture of 640 x 360 depths 57 / 49, its levels 2.4 / 2.8.

## Textures

`engine/render/TextureCodec.h`, `DdsTexture.h` and `TextureBcEncode.h` declare the functions, `engine/render/fledge/TextureFiles.cpp` and
`TexturePack.cpp` call the Fledge code. A picture is unpacked in one call (`decodePicture`); a call for one block (`decodeBlock`) costs
1 µs, so do not call it for each block of a picture.

Different from the C++ before:

- A KTX2 or DDS file larger than 2 GB is refused.
- All levels of a KTX2 file are checked before the first is unpacked, so a file with several faults may be refused with another message.
- A JPEG in a BLP whose channels do not divide each other (3 to 2) is read in proportion; the C++ read outside its memory. Values beyond
  the range of an integer go to its end.

2048 x 2048 pixels to RGBA, milliseconds before and now (Linux container, x64, GCC, other work on the machine): ETC2 21 / 32, ETC2 with
alpha 25 / 41, EAC 12 / 31, BC1 8 / 25, BC3 12 / 28, BC4 10 / 24, BC5 63 / 38, BC7 130 / 90. These are paths of a graphics card without the
format and of tools: the client gives the blocks to the card.

Noise of 1024 x 1024 pixels packed: BC1 21 / 13, BC3 38 / 39, BC4 22 / 28, BC5 42 / 54; the next smaller level 9 / 17, of colours 47 / 21, of
normals 11 / 16.

`GPU-TWIN: exempt` for reading files: the work is a stream of bits at load time, and a card that has the format takes the blocks as they are.
Packing and smaller levels have their twin in `engine/compute/shaders/block_textures.fdg`. `SIMD: exempt`: the C compiler makes vectors of
the loops where it can; blocks go through tables and bits.

A generated picture takes a seed of 53 bits (the C++ took 64). 1024 x 1024 pixels, milliseconds before and now: noise 145 / 92, brick 123 / 82,
wood 181 / 117, hexagons 88 / 72. `engine/render/shaders/texture_patterns.fdg` is the twin on the graphics card.

## Relief

`engine/render/MacroNormal.h` declares the functions. 512 x 512 normals, 767 rounds: 1.4 / 2.5 seconds; it runs at import only. One sample of a
relief: 65 / 76 ns. `GPU-TWIN: exempt`: each round needs sums over the whole tile in a fixed order, and the result is a part of the asset.

## Numbers of materials

`engine/render/Subsurface.cpp` and `MacroProfile.cpp` call them; both are in the library `nemi_materials`, also for programs without models. The
presets of light inside are in `engine/assets/materials/subsurface-presets.json`; `tools/render/gen_subsurface_presets.py` makes
`subsurface_presets.fdg` of them. What stays in `MacroMaterialBlock.h` are the data and small functions that headers of shaders use.

glTF reads light inside with the same code. A number of JSON above 1.8e308 is a fault of the text. In a glTF a seed of a grain above 2^53 needs
quotes, else it loses digits; elsewhere it does not.

Nanoseconds before and now: rows for the shader 31 / 77, a check of a MACRO profile below 1 / 57, a grain 43 / 109. Microseconds: to read a
profile 1.5 / 2.0, a preset of light inside 2 / below 1. A plan of 256 patches, 1365 nodes: 0.07 / 0.10 ms.
`GPU-TWIN: exempt`: reading and checks at load time. The shaders of MACRO find grains per pixel (`macro_analytic`); the plan is their
reference on the CPU.

## What Fledge has ready

Look into `packages/` and `spec/modules/` of Fledge before each new part. General algorithms are used from there and extended there by a pull
request; the engine keeps no copy (owner, 2026-12-28). In use: `decimate`, `zstd`, `json`, `encoding`, `math`, `sort_by`, `collections`,
`noise/picture` (texture generator), `noise/lattice` (MACRO), `spatial/curve` and a mesh prepared once for many reductions (`decimate`, both STRATA).
`noise`, `spatial` and `decimate` are pinned to the commit of chromealex/fledge pull request 76 until it is merged. Waiting for the next compiler: `url.decode_loose` (names in glTF), `unicode.from_utf16`
(XML), `random.mix`.
For the next parts: `image` in place of stb, `inflate`, `simd`, `glyphs`, `vk`, `webgl`, `webgpu`, `com` with `fledge bind` for Direct3D 12, `objc` for Metal.

## MACRO in detail

Before and now: 64 x 64 grains 0.98 / 0.51 ms, 64 x 64 cells 2.09 / 1.00 ms, a colour 743 / 633 ns, the colour of a grain 1556 / 1244 ns, the
points of a grain 27.1 / 18.2 ms, a point of a picture 228 / 349 ns (calls into the library are most of it).

`engine/render/MacroGrains.cpp`, `MacroReliefRays.cpp` and `MacroOptics.cpp` (library `nemi_materials`) call the parts for single rays and places. Ground that only the
engine knows is a function that Fledge calls. Nanoseconds of one call before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| which parts of the shader a material needs | 57 / 78 | 67 / 105 |
| the same of one without MACRO | 0.7 / 1.1 | 0.7 / 1.7 |
| numbers for the shader | 228 / 187 | 245 / 243 |
| two materials alike | 450 / 382 | 548 / 556 |
| light and coat of a place | 95 / 172 | 101 / 159 |
| ray to grains of layout 1 | 801 / 443 | 941 / 651 |
| shade of grains of layout 1 | 681 / 391 | 941 / 611 |
| ray to grains of layout 9 | 1492 / 943 | 1496 / 983 |
| shade of grains of layout 9 | 1634 / 1019 | 1650 / 1174 |
| ray to grains of layout 10 | 1393 / 812 | 1429 / 1000 |
| shade of grains of layout 10 | 1444 / 860 | 1560 / 1242 |
| ray to heights | 196 / 218 | 204 / 269 |
| ray to finer heights | 620 / 639 | 606 / 566 |
| ray to grains on heights | 1754 / 1209 | 1847 / 1595 |
| ray at a triangle with grains | 74 / 115 | 41 / 122 |
| ray at a triangle with heights | 79 / 134 | 84 / 154 |
| whether a triangle can have grains | 149 / 140 | 137 / 179 |
| ray to a steady field | 124 / 189 | 116 / 203 |
| ray to any field | 309 / 445 | 282 / 390 |

What is still slower are calls that calculate little: 30 to 60 ns of each are the way into the library. The requests 83, 86, 87 and 89 of the Fledge repository cut that.
The star of layout 9 has its own way through the 19 prisms in `grain_shapes.fdg`, 20 times faster than that of the shaders; a test compares the two.

Squares of the screen on the card are `macro_tiles.fdg`: the kernels and their checks, a square drawn three times from the draws of the scene, pictures and
buffers for eight squares, the list of draws, wishes, turns of views. `macro_sites.fdg` has the same for single places on the CPU, and the numbers for
the kernels. 30,000 random games of eight frames (181,000 squares drawn, 20 million calls of the device, a third with refusals) give the same calls and
answers as the C++. A device is known by its address, not by a lease: whoever makes a new device closes the rooms first.

## Choices of a frame in detail

Nanoseconds of one call before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| a frame of the quality | 8.3 / 48 | 7.0 / 38 |
| a frame of the reflections by rays | 5.2 / 74 | 5.2 / 62 |
| a plan of the lens | 64 / 50 | 54 / 87 |
| samples of the lens | 17 / 21 | 0.7 / 34 |
| squares of the screen, 600 ask | 19815 / 7971 | 22211 / 7676 |
| squares of the screen, 20 ask | 414 / 492 | 528 / 476 |
| the turn of a view | 9.6 / 71 | 9.0 / 54 |
| a pixel of four samples | 55 / 55 | 78 / 56 |
| 200 lamps, 20 move | 6510 / 5965 | 6254 / 5654 |
| a grid around 200 lamps | 471 / 580 | 390 / 503 |
| cells of 200 lamps | 395469 / 326661 | 286351 / 324251 |
| rooms of a frame | 452 / 583 | 528 / 474 |

The governors, the turn of a view and the samples of the lens are asked once a frame for a view and calculate next to nothing: what they take is the way into the
library (requests 83, 86, 87 and 89 of the Fledge repository). Squares of the screen are looked for one by one while few are wanted, before they were all sorted.

Differences: `QualityGovernor::reset` also forgets the time of the measurement that it cuts off; before, that time counted into the next one.
The places of the 48 samples of the lens are calculated, with the same nine digits as in the shaders.

## Cameras in detail

Nanoseconds of one call before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| a frame that follows | 201 / 174 | 104 / 170 |
| a frame on a boom | 165 / 198 | 92 / 182 |
| a place on a rail | 153 / 183 | 164 / 173 |
| the same at an even speed | 5664 / 4594 | 7174 / 4720 |
| a straight rail | 18 / 46 | 27 / 50 |
| shaking | 146 / 100 | 62 / 96 |
| a frame over a planet | 136 / 251 | 98 / 242 |
| a move of the mouse | 14 / 24 | 5.4 / 24 |
| a camera of the eyes | 5.1 / 32 | 8.6 / 39 |
| a rig of the scene | 242 / 314 | 190 / 230 |

Each of these is asked once a frame for a camera, so the way into the library (requests 83, 86, 87 and 89 of the Fledge repository) is most of what is slower.

`GPU-TWIN: exempt`: one camera a frame, read by the CPU at once.

`world_cameras.fdg` is what reads the components of a world: which cameras see something, the rig of each (its state too), rails, shaking, the angle of a lens,
and the choice between cameras with a change from one to another. Its components keep `f64`: authored numbers of both numeric modes fit exactly, and no
result goes back to the simulation. The tree of the scene gives places by a function (`stands`). Compared with `CameraRigEvaluator`, `visitEcsCameras` and
`CameraDirector` of 71045111d8 on 6300 random games of 30 frames with six entities that come, go and change: 15.4 million numbers, all the same. The C++ takes the
angle of a camera over a shoulder from its settings, checks it and does not use it; so does Fledge.

`surface_history.fdg` names what a surface is made of by numbers that are never used again, where the C++ holds weak pointers; `lives` says what is still there.

`walk_clips.fdg` makes clips of the numbers of `walk_loop.fdg` and its neighbours, for a `skeleton.Skeleton`. Compared with `Walks.cpp` on 520 random figures (whole
motions, loops with their quality and held feet, walks by rule, spoiled files): 2.5 million numbers, names and errors, all the same.

## Shadow pages in detail

Nanoseconds of one call before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| windows around the eye | 144 / 106 | 144 / 104 |
| the page a pixel reads | 255 / 102 | 216 / 128 |
| a box in the plane of the sun | 28 / 63 | 30 / 58 |
| the matrix of a page | 63 / 73 | 56 / 56 |
| a box joined with all | 68 / 80 | 52 / 89 |
| one side of a lamp | 122 / 79 | 71 / 91 |
| a box in the map of a lamp | 157 / 182 | 148 / 151 |
| whether a set of maps is valid | 186 / 263 | 168 / 202 |
| 1200 seen pages and those beside them | 198645 / 90776 | 108830 / 80977 |
| a frame of the pages of the sun | 678222 / 89539 | 630833 / 96785 |
| the slot of one page | 41 / 45 | 37 / 46 |
| 1200 seen pages of lamps | 1035796 / 102526 | 957789 / 102086 |
| 200 pages laid into one picture | 5751 / 2277 | 2734 / 2347 |
| what a scene asks for | 432908 / 69194 | 363941 / 82984 |
| the matrix of what is drawn at once | 28 / 73 | 32 / 76 |
| the ground under a lamp | 64381 / 33869 | 40774 / 35310 |

Pages are looked up in one table by their place, before they were sorted again and again: that is the frame of the pages.
What one pixel or one box asks costs the way into the library; the shaders do this work for a picture, and whole lists of boxes go through one call.

The filters are the reference for the shaders of the renderer. Still C++: the packets for the graphics card.

## Casters of shadows in detail

Nanoseconds of one call before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| the leaves of a model of 8192 triangles | 1367347 / 455224 | 1327918 / 473272 |
| 512 leaves in the map of the sun | 54180 / 38726 | 45332 / 29239 |
| a tree over them | 31713 / 24452 | 41220 / 25070 |
| what a page draws of them, by the tree | 1676 / 1134 | 1519 / 928 |
| the same one by one | 9087 / 3704 | 8304 / 3193 |
| where that lies on the graphics card | 309 / 258 | 394 / 308 |
| 512 leaves in the map of a lamp | 132714 / 102485 | 123875 / 82954 |
| what a page of it draws | 2491 / 1206 | 2391 / 1306 |
| which leaves 32 pages would like | 169428 / 58739 | 163484 / 30951 |
| whether a rigid caster is valid | 24 / 74 | 18 / 79 |
| whether a moving caster is valid | 1006 / 610 | 747 / 504 |
| the place of a caster | 166 / 157 | 55 / 136 |
| a frame of 1000 casters, 400 move | 1579972 / 1341296 | 1709847 / 1015621 |
| what a page draws of 1000 | 16230 / 8708 | 15197 / 3728 |
| a frame of 600 rigid casters | 261727 / 350583 | 326075 / 162998 |
| what a page draws of 600 | 7147 / 5503 | 6840 / 2120 |
| the same casters for lamps | 1391021 / 1094029 | 1542316 / 815613 |

A frame hands all its casters over at once: they are flat records now, and a page asks once which of them it draws, and which of them together.
What one caster asks alone costs the way into the library.

Different from before: when more than 256 casters change for lamps, everything is drawn again only if the further ones touch a map of a lamp; when a
frame is refused, its counts stay 0. Still C++: the packets for the graphics card, the sources of casters (`SunShadow*Source.h`) and the drawing itself.

## PRISMA in detail

Nanoseconds of one call before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| the look "cinematic" read | 6412 / 5367 | 6455 / 5411 |
| settings of 4 to 8 effects read | 15392 / 11958 | 15284 / 11745 |
| the same repaired | 1571 / 519 | 1379 / 467 |
| the same written | not measured again | 6300 / 6900 |
| their cost for the editor | 36563 / 37462 | 39203 / 37462 |
| zones mixed for a camera | 3707 / 3762 | 3611 / 3452 |
| work of one effect | 7.0 / 48 | 7.0 / 49 |
| one plan | 3.0 / 3.0 | 3.0 / 3.0 |
| a number of an effect by name | 25 / 15 | 25 / 12 |
| a frame of 14 passes planned | 2961 / 2655 | 2602 / 2393 |

The settings of a game are read in one call. C++ keeps the list of effects it was given once, because the renderer asks for numbers by name.
What one effect costs is asked by the editor only; most of its time is the way into the library.

The numbers of a frame, nanoseconds before and now: the last pass 810 to 930 / 340 to 450 with Clang, 890 to 1020 / 500 to 860 with GCC; frames
brought together 105 / 60 and 117 / 75. `Prisma::runSteps` draws a chain that Fledge planned, directly or through the render graph
(`NEMI_PRISMA_GRAPH_*`).

Still C++: the frame compositor, live tuning (`PrismaLiveTuning.h`) and the renderer `Prisma.cpp`.
`tools/prisma/make_style_presets.py` writes `post_styles.fdg` now.

Shader graphs: 400,000 random graphs, three quarters of them with something wrong, and those of the repository gave the same texts, numbers and errors as
the C++. A graph takes 14.5 us, before 21.7. One text differs: "shader graph: " now stands before the error of a budget with an exponent, too.

## STRATA

`strata.fdg` builds the whole tree in one call; `engine/render/StrataBuilder.h` and `StrataSeamTopology.h` declare it. A mesh with both a triangle
that names a point twice and an edge that is there twice may be refused for the other of the two. 245000 triangles: 2.1 / 0.8 seconds.
What works on a group gives back a number, so that its memory is free at once: with arrays as results the same took 15.8 seconds.

`strata_seams.fdg` checks the borders between parts. Its tree has the segments in the order of a curve through space, where the C++ sorted at
every level. A model of 1.26 million triangles in four parts, milliseconds before and now: 595 / 325.

`strata_cook.fdg` and `strata_pages.fdg` have the formats of the files; `StrataCooked.cpp` and `StrataDiskPages.cpp` read and write the bytes, and the second
one keeps the threads. Files are the same byte for byte as before. An archive is written in one pass, its list of pages again at the end. The places of
packed pages need one rounding for a product and a sum, which Fledge has only on graphics cards: `_on_grid` does it.

Different from the C++ before: a cluster of 2^31 indices or more is refused (its triangles were counted before that), and a cooked file over 2 GB too.

2.8 million triangles in 21845 clusters, milliseconds before and now: key 31.8 / 17.1, writing a cooked file 141 / 135, reading it 33 / 34.5, choosing clusters
0.12 / 0.12, an archive 1264 / 390 (packed 3740 / 3640), opening it 59 / 50, a page 0.032 / 0.013 (packed 0.047 / 0.047).

`strata_room.fdg` decides which pages of a model stay in memory: `StrataIndexResidency.cpp` keeps the lists and reads the pages that it asks for.
Shares of a budget are exact now; for sizes of exabytes the C++ was one byte off. The vertices of each part of a model are gathered by `strata.part_of`.

`strata_tree.plan` gives the clusters to draw in a picture in one call: it calculates the error of a cluster when it comes to it, so no list for the
whole tree is filled. `engine/render/StrataView.cpp` calls it.

Microseconds before and now, 4506 clusters: pages for the same view 96 / 34, for another one 327 / 218, whole models 45 / 31, the shares of 40 models
2.3 / 1.8. A picture of 60 clusters 6.0 / 5.2, of 20000 clusters 1130 / 870.

`GPU-TWIN: exempt`: work at import, whose steps depend on each other, and files; choosing clusters is `engine/compute/shaders/strata_select.fdg` there.
`SIMD: exempt`: tables of points and edges, hashes of one word after another; the columns of packed pages have no checks inside, so the compiler makes
vectors of them.

## Graphs of textures in detail

A graph is read once, its functions are put in its place and every property is checked (`texture_graphs.fdg`). `texture_draw.fdg` draws a place for
all points at once, a formula too: each step of it goes over a row of points. `texture_shaders.fdg` writes the Metal and the GLSL of the same places;
the functions of `engine/render/shaders` that both call stand in the texts by name. The fine structure of MACRO on the CPU is the module of the shaders
itself. The drawing is the reference for the graphics card. `SIMD: exempt`: the C compiler makes vectors of the loops over the rows.

Milliseconds of 256 x 256 points before and now, and microseconds of the rest, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| noise in four sizes | 8.5 / 5.0 | 7.1 / 5.7 |
| a pattern of bricks | 6.8 / 5.9 | 8.9 / 8.6 |
| grains of MACRO | 70.9 / 25.2 | 66.6 / 27.6 |
| noise and a sum | 13.7 / 2.1 | 7.3 / 2.2 |
| gradient and warp | 16.0 / 1.9 | 9.8 / 1.6 |
| gradient and a formula | - | 5.7 / 0.9 |
| gradient and blur | - | 13.5 / 3.5 |
| reading a graph, us | 52 / 33 | 44 / 35 |
| the shader of a graph, us | 35 / 30 | 16 / 20 |
| the shaders of all places, us | 116 / 88 | 64 / 68 |
| how long nine places are needed, us | 0.47 / 0.74 | 0.36 / 0.47 |
| whether an order of passes is right, us | - | 0.05 / 0.10 |

Differences on purpose: every refusal is a `std::invalid_argument`, also of a document that is no graph at all; of several mistakes another one can
be named first where pictures from files are read; a number that is spelt wrong, like `9-1`, is refused and not read up to the mistake; the text of a
shader no longer depends on the compiler of the engine (GCC wrote the reads of the channels of a long colour formula in the opposite order).

## Rays through the relief of a graph in detail

`relief_graph.fdg` turns the places that the heights need into at most 24 steps and answers rays without a picture. It is the reference of
`engine/render/shaders/macro_trace.fdg`; the patterns are the module of the shaders itself. `SIMD: exempt`: the parts of one ray depend on each other.
Nanoseconds before and now, Clang on both sides: checking a graph 604 / 2746, its steps 1410 / 3372 (the properties cross as JSON text, once for a
material), its lines 9816 / 7330, its name 282 / 949, the height at a place 1207 / 650, a ray 101966 / 52786, two rays 103642 / 53937, how much is
shown 3 / 22 (the way into the library). The name of a graph is a text now; it is kept only in memory.

## Rays through relief from one frame to the next in detail

The headers now only declare; `engine/render/MacroSurfaceRayHistory.cpp` and `MacroSurfaceRayPieces.cpp` hand the numbers over. The rows for the
graphics card keep their layout. The tree of boxes comes from the package `spatial/bvh`.

Different from before:
- The package puts the boxes of a tree in order by their low corners, the C++ did by their middles, so other faces share a box. On 3000 patches and
  147250 lines a line visits 25.74 boxes on average in both, at most 77 in both. Every other result is equal bit for bit.
- A patch whose first index is above 2147483647 is refused; before the limit was 4294967295.

Compared with the C++ before on 35 million numbers from random and spoiled inputs (Clang and GCC); digests in tests/fledge/relief_history.cpp.

Before and now with Clang, ns: patch of 128 triangles 16700 / 8100, eight patches as a table 480 / 560, rows of 8 receivers 8900 / 6900, plan of
a piece 6500 / 4800 and of a patch 3800 / 3200, matrix back 250 / 160, patch of a cluster 2600 / 2350. Slower are small pieces of work that C++ made
part of the caller, now one call each: a pixel in two frames 2330 / 2570, its surface 43 / 100, packing it 7 / 60, a flat piece 105 / 300, sorting 128
triangles 1500 / 2100, finding 64 of them 780 / 1300, rows without a plan 150 / 250, one jitter 46 / 210, limits and counts of a frame 1 / 30 to 60.
A frame makes some dozens of these calls, a few microseconds in all; the rays of pixels run on the graphics card.

## Lamps of a frame in detail

`Lights.cpp` keeps the pictures, buffers and draws of the graphics device; what goes into them is written by `lamp_frame.fdg`. Rooms without sky are
its last part, called from `engine/render/fledge/InteriorVolumes.cpp`.

Different from before: dark spots under things become corners when they are drawn, not when they are added, so a prepared frame that is swapped back
has its own spots again (the C++ kept those of the refused one).

Compared with the C++ before on 40 million numbers, everything a graphics device gets (Clang and GCC): equal bit for bit; digests in
tests/fledge/lamp_frame.cpp. Before and now with Clang, ns, for 8 / 60 / 1000 lamps:

| | before | now |
|---|---|---|
| begin a frame and add the lamps | 699 / 916 / 6343 | 270 / 388 / 5900 |
| which lamp gets a shadow | 75 / 121 / 1262 | 127 / 189 / 1405 |
| the map | 502 / 2922 / 47557 | 496 / 2263 / 33429 |
| glows, beams, 30 dark spots, with adding them | 1655 / 2675 / 23369 | 1023 / 1826 / 19534 |

The sky in 12 rooms takes 195 instead of 167 ns; the shaders have their own copy of it.

## Light that is worked out when a scene loads in detail

The tree is the one of baked light (`ray_tree.fdg`): fewer boxes are met than in the C++ tree that halved the number of triangles, and the nearer half is
asked first. `StaticShadowGeometry::build` puts the triangles in the order of its leaves, another one than before, and the same with every compiler.
Where a ray meets the edge of two triangles, either may be the first.

Compared with the C++ before on 18.5 million numbers: rays, light maps, probes, bounces, grids, files, about 5000 spoiled files and settings (Clang
and GCC): equal bit for bit; digests in tests/fledge/baked_light.cpp. Before and now with Clang, a room of 43200 triangles, ms:

| | before | now |
|---|---|---|
| tree | 9.4 | 12 |
| 1000 rays | 1.8 | 1.0 |
| light map of a lamp, 64 pixels a side | 33 | 15 |
| 75 probes | 30 | 14 |
| sun and sky, one bounce / three | 50 / 294 | 23 / 118 |
| what 8 lamps throw back into the probes | 455 | 217 |
| grid of 300 lamps / with 30 light maps | 2.0 / 9.0 | 0.4 / 4.6 |
| file of a grid of 1 million rows, written / read | 38 / 25 | 34 / 21 |
| how open 9000 corners are | 174 | 73 |

The tree takes longer to make and is back after 4000 rays; a light map of 64 pixels a side is 24576. A lamp that is dimmed takes 0.19 instead of
0.17 µs.

`GPU-TWIN: exempt`: all of it is done once for a scene; the shaders read the grid.

## Light that comes back from walls while it changes in detail

The grid of probes on the CPU is the reference for `gi_probes` on the graphics card and the way where there are no compute shaders. The headers only
declare now; `engine/render/fledge/{GiLattice,GiBounce,GiTree,GiPages}.cpp` hand the numbers over, and the rows for the card keep their layout.
Pieces of a world lie in a sorted list (`GiGpuPagedBvhArena`), before in a map.

Compared with the C++ before on 316 MB of numbers: grids that move and change, probes, trees, spoiled trees, pieces that come, change and go, layers of
light (Clang and GCC): equal bit for bit; digests in tests/fledge/probe_light.cpp. Before and now with Clang, µs:

| | before | now |
|---|---|---|
| take 32 of 16384 probes / by what matters | 457 / 857 | 147 / 666 |
| a box of 8 x 8 x 8 changed / the grid moves by a cell | 3.3 / 27.3 | 2.2 / 21.1 |
| a probe in 64 pieces / in one tree, 3 lamps | 102 / 44 | 99 / 29 |
| a ray through 64 pieces | 2.3 | 2.2 |
| tree of 200 / 8000 triangles | 23.5 / 5930 | 16.1 / 4700 |
| a ray through it | 0.39 / 3.2 | 0.38 / 3.0 |
| check it | 22 / 862 | 5 / 174 |
| boxes level by level | 26 / 1020 | 13 / 572 |
| what differs | 0.80 / 30 | 0.72 / 19 |
| place 64 pieces / when nothing changed | 1253 / 998 | 1117 / 1064 |
| replace a piece of 200 triangles / publish 64 pieces | 12.1 / 3.0 | 18.2 / 3.9 |

Slower are the last row, whose tree is the better one of `ray_tree.fdg`, and calls that C++ made part of the caller: a probe is done 3 / 27 ns, a change
of the world 101 / 228 ns, the light at a point 42 / 74 ns.

`GPU-TWIN`: the grid is the twin of `gi_probes`; trees are made on the CPU and read by the card. `SIMD`: the boxes of a node are met four numbers at once.

On the graphics card (`gi_card.fdg`): `GiGpuSmallScene.h` and `GiGpuPagedCasterPacket.h` only declare now, `engine/render/fledge/GiCard.cpp` hands over what
they hold. Sent are the pieces of 4 KB whose bytes changed, as before. 7903 good changes and answers of random scenes on a device that sometimes refuses give the
same 37747 calls as the C++ before (`tests/fledge/light_card.cpp`). `gi_card.fdg` also has the rules of grids around a camera of `GiMainGpuBridge.h`, and
`caster_refit.fdg` the calls of `GiGpuCasterRefitMetal.h` and `GiGpuClusterCasterBatch.h`: equal for 200000 random grids and 60000 random batches.

What a scene keeps from frame to frame is in Fledge for Fledge, without a side in C++: `gi_queue.fdg` (which probes are next, the time they may take),
`gi_world.fdg` (pieces of a world, their trees, pages on the card, which of them light can meet), `gi_probes.fdg` (the processor's grid and its picture),
`gi_frames.fdg` (up to three grids around the camera on the card) and `gi_host.fdg` (settings of a game, the choice between both, changes while frames go on).
Random scenes on a device that sometimes refuses, loses frames or stops give the same calls and answers as the C++ of 71045111d8: 6000 scenes on the card
(6.6 million calls), 6000 on the processor, 1500 worlds of pages, 3000 games with settings, some of them wrong. One text differs: after a refused move of the
grids the C++ could still say "waiting for prior GPU users" of an earlier frame, Fledge says why it was refused. Their speed is not measured yet.

`gi_holes.fdg` holds what a ray of this light finds on a leaf with holes, on grains and on relief: 34,000 random scenes with 1.3 million rays give the
same hits as the C++ (431 ms before, 373 ms now for 220,000 rays, GCC). `gi_movers.fdg` puts triangles that move into the frame of the card: streams of
vertices a kernel wrote, groups of triangles the card chose, bodies with joints. 40,000 random frames, a third with refusals, give the same calls and
answers. Two differences: the C++ asked a model whether its vertices were kept in memory, a model in Fledge keeps none; what lies beside the triangles is
asked once more after encoding whether it is still true, whatever its kind (the C++ asked only relief of land).

## Lamps of LumaWeave in detail

`luma_lights.fdg` says how large a picture and how many tries a view may have, slows down when the card is late, gives the light of all lamps at a
place as the reference of the shader `luma_direct`, and writes the rows that this shader reads. `moving_lamps.fdg` moves lamps by the time.

Compared with the C++ before (Clang and GCC): equal bit for bit; digests in tests/fledge/luma_lights.cpp. If a file of settings has the same key twice,
the last one counts, before the first one. Before and now with Clang, ns:

| | before | now |
|---|---|---|
| light at a place, 30 lamps / 1000 lamps | 249 / 8805 | 248 / 7571 |
| 4 tries | 266 | 299 |
| rows of 30 / 1000 lamps | 52643 / 351034 | 50582 / 328566 |
| keep 64 of 1000 lamps | 32324 | 27868 |
| read a set of moving lamps / 200 lamps at a time | 2326 / 13699 | 3612 / 9820 |
| limits of a view / a frame of the pace / one row | 7 / 3 / 3 | 42 / 42 / 50 |

The last row is once for a frame, or for a lamp that changed.

`distance_tree.fdg` halves the triangles of a node by their middles. Which triangles a leaf has is as before; their order in it came from the C++
library and is now the same everywhere. Compared as sets: equal bit for bit; digests in tests/fledge/distance_tree.cpp. Before and now with Clang, µs,
for 200 / 20000 triangles:

| | before | now |
|---|---|---|
| build | 13.1 / 7230 | 12.5 / 5410 |
| move | 1.64 / 318 | 1.31 / 236 |
| pack for the card | 4.64 / 888 | 3.94 / 777 |
| nearest triangle | 1.11 / 44.3 | 1.27 / 35.2 |

`surface_table.fdg` was compared with the C++ on 30000 sets of points, good and spoiled: the table, the refusals and the light at 100000 places are equal;
a table takes 19 instead of 32 µs. Nothing calls it yet, as nothing called the headers. The headers of bricks and of pages of distances
(`LumaWeaveHybrid{SparseSdfPolicy,SdfClipmap,SdfBrickPool}.h`) had no caller either and are `distance_bricks.fdg`, which now also writes distances
with a sign. `LumaWeaveHybridSdf*` headers that only bound buffers of kernels that are in Fledge are gone.

`GPU-TWIN`: `luma_direct`, `field_make`, `ao_trace`, `surfaces_of` in `probe_lamps`.

## Shadow casters, probe grids, dark corners, the sky and mirrors in detail

Compared with the C++ before (Clang and GCC): equal bit for bit, except the ways that a rough surface looks, whose sines are worked out in f64 now
(at most 6e-8 apart; the light of the sky itself is equal). Digests: tests/fledge/{cast_rows,probe_grids,ao_covers,screen_needs,sky_light}.cpp.
Different from before: what is not a number becomes 0x7e00 in 16 bits, whatever its bits were; if the settings of a mirror have the same key twice,
the last one counts; an `.exr` or `.hdr` file above 2 GB is refused.

Before and now, µs:

| | before | now |
|---|---|---|
| light of the sky, GCC / Clang | 1148000 / 1041000 | 574000 / 508000 |
| moving a grid of 16384 probes | 117 | 15 |
| parts of a material that show | 0.32 to 0.47 | 0.08 to 0.10 |
| grains that a camera sees | 190 | 105 to 151 |

Slower, to be made faster before 6.0.0, µs:

| | before | now |
|---|---|---|
| rays through casters, Clang | 1 | 1.03 |
| place of a probe in the picture, GCC / Clang | 0.012 / 0.014 | 0.028 / 0.026 |
| five levels of a grid, Clang | 0.353 | 0.418 |
| rays for 16 probes, Clang | 0.478 | 0.775 |
| budget of a frame | 0.002 | 0.018 |
| the least and the most of 1024 x 1024, Clang | 381 | 901 |
| keeping a picture without copies, Clang | 1178 | 1727 |
| a page of leaves, Clang | 935 | 1268 |
| smaller copies, GCC | 2290 | 2604 |
| sizes of the pictures of depth | 0.02 | 0.08 |
| a frame of MACRO needs starts | 0.004 | 0.85 |
| rectangle of a box, Clang | 0.093 | 0.123 |
| 100 boxes | 9.9 | 14.7 |
| how much a surface throws back, one place, GCC / Clang | 7.7 / 8.6 | 22.9 / 12.5 |
| one mirror on the screen, Clang | 0.105 | 0.153 |

`GPU-TWIN`: the light of the sky has one. `GPU-TWIN: exempt` for the rest: files that are read once, and choices of a few microseconds a frame.

## Cameras of a scene, air, skins of matter, moved vertices and models before drawing in detail

Compared with the C++ before (Clang and GCC): equal bit for bit. Digests: tests/fledge/{mannequin,ground_tread,camera_views,skin_covers,air_passes,
matter_skins,model_picks,moved_vertices,scene_groups,model_rows}.cpp.
Different from before: an id of a fog region written as `1e1` is refused with "invalid volume id"; faults of cameras that share a texture are told in
the order of the cameras; the largest pictures of a budget that have the same size come in the order of the pictures; a triangle that names a vertex
that is not there is an error when a model is finished (the C++ read outside its memory).

Before and now, µs, GCC / Clang:

| | before | now |
|---|---|---|
| a figure by rule | 1222 / 1150 | 718 / 853 |
| skin of hot matter | 1195 / 1107 | 684 / 698 |
| skin of a soft body | 8.98 / 32.2 | 6.95 / 8.6 |
| boxes of baked figures | 917 / 818 | 524 / 606 |
| 20 000 triangles put into the simple model of a group | 9043 / 12190 | 883 / 760 |
| boxes of 100 000 triangles | 1503 / 1181 | 909 / 733 |

Slower, to be made faster before 6.0.0, µs, GCC / Clang:

| | before | now |
|---|---|---|
| a body by rule | 284 / 301 | 353 / 352 |
| a frame of 20 bodies on plants | 10.9 / 16.0 | 13.3 / 17.8 |
| how far one plant bends | 0.033 / 0.036 | 0.079 / 0.078 |
| plan of 4 cameras | 1.24 / 0.98 | 1.84 / 1.86 |
| views of a cube, Clang | 0.17 | 0.24 |
| settings of a camera | 1.37 / 1.23 | 4.65 / 4.50 |
| settings of the sky, Clang | 0.31 | 0.78 |
| light of the sky, Clang | 1.72 | 1.83 |
| a frame of the sky | 0.33 / 0.34 | 0.38 / 0.39 |
| a frame of fog | 0.37 / 0.25 | 0.45 / 0.36 |
| fog at a place, GCC | 1.04 | 1.11 |
| a frame of rain | 398 / 335 | 580 / 494 |
| one more box in a mesh, GCC | 0.314 | 0.393 |
| a tile of soft ground, GCC | 51.2 | 56.2 |
| boxes of joints | 704 / 752 | 1278 / 1343 |
| a part of a figure in a pose | 0.84 / 0.83 | 1.05 / 1.06 |
| rows of a baked table | 0.002 / 0.004 | 0.028 / 0.030 |
| a picture half as large, Clang | 574 | 853 |
| a budget that everything fits in | 0.102 / 0.101 | 0.275 / 0.299 |
| a ray through a few triangles | 0.010 / 0.009 | 0.120 / 0.112 |
| one leaf in the wind | 0.024 / 0.033 | 0.183 / 0.178 |
| how far wind moves at most | 0.000 / 0.014 | 0.017 / 0.017 |
| 20 000 triangles with joints and faces | 4143 / 2990 | 4256 / 5392 |
| 20 000 still triangles as casters | 1875 / 1850 | 2705 / 2826 |
| groups of 2000 instances | 1010 / 1387 | 1550 / 1764 |
| whether a group is far, GCC | 0.105 | 0.170 |
| boxes with four faces | 2911 / 2205 | 3085 / 2686 |
| a clip by its name | 0.009 / 0.010 | 0.306 / 0.375 |
| a clip by a part of its name | 0.347 / 0.360 | 0.372 / 0.425 |
| a built solid of 20 000 vertices, GCC | 1366 | 1410 |

`GPU-TWIN`: wind, joints and plants under feet are the shaders' own calculation; the C++ side is asked only where the CPU needs the places.
`GPU-TWIN: exempt` for the rest: choices of a few microseconds a frame, or work once for a model.

## Sprites and the tables of rays

Compared with the C++ before (Clang and GCC): equal bit for bit. Digests: tests/fledge/{sprite_rows,ray_tables}.cpp. The memory of the tables
stayed the same over 200 000 frames.

Slower, to be made faster before 6.0.0, µs, GCC / Clang:

| | before | now |
|---|---|---|
| corners of a sprite | 0.140 / 0.118 | 0.259 / 0.247 |
| a frame of 2000 sprites with shadows, GCC | 512 | 532 |
| tables of 5000 things that stand still | 804 / 440 | 924 / 724 |
| tables of 5000 things that all move | 839 / 448 | 898 / 754 |
| tables of things that come and go, Clang | 1114 | 1226 |

## The scene of rays

Compared with the C++ before (Clang and GCC): the same calls of the card, lists and numbers in 7500 random frames (tests/fledge/ray_scene.cpp).
Different from before: when more structures wait to be packed than a frame may pack, others come first (the order was that of a hash table);
if the card refuses more than 64 new structures in a frame, the rest waits for the next.

A frame, µs, GCC / Clang, before and now: 5000 things that stand still 3133 / 3064, now 1565 / 1529; all move 3216 / 3132, now 1630 / 1555;
all bend 1121 / 1066, now 1151 / 1091 (a little slower, to be made faster before 6.0.0).

A state that calls C through a function value never frees what an operation makes, since the compiler does not know what that function keeps.
Through a door (`gpu.ask`) it does.

## Lamps with shadows, memory of dark corners, costs of ground

Compared with the C++ before (Clang and GCC): equal bit for bit. Digests: tests/fledge/{lamp_choice,ao_ranges}.cpp.

| What, µs | GCC before | now | Clang before | now |
|---|---|---|---|---|
| choice among 200 lamps | 119.6 | 39.2 | 152 | 32.2 |
| choice among 8 lamps | 4.93 | 4.59 | 6.41 | 3.55 |
| 8 lamps of a surface | 10.7 | 5.07 | 15.6 | 5.07 |
| maps of one lamp | 0.794 | **1.051** | 1.229 | 1.239 |
| a piece of memory taken and given back among 200 | 0.175 | **0.293** | 0.174 | **0.309** |
| 512 trees joined | 4.11 | **4.96** | 4.53 | 4.48 |
| a moved box | 0.052 | **0.068** | 0.048 | **0.060** |
| whether a pass draws a thing | 0.011 | **0.014** | 0.010 | **0.012** |
| fourteen windows of measured pictures | 22.2 | **50.7** | 22.4 | **40.5** |

Bold: slower, for the work on speed before 6.0.0. `GPU-TWIN: exempt`: they decide what the card does. `SIMD: exempt`: short lists.

## The order of drawing models

`Renderer3DModelPass.cpp` gives `draw_order.fdg` a row for each visible part, once for a pass; the groups that share a page of memory are found, the
renderer may take some back (`batch_choice.fdg`), and the parts are put in order. The same order as before in 6000 random passes
(`tests/fledge/draw_order.cpp`), but for what is seen through: parts at equal depth now keep the order of the scene, before they had none.

A pass, us, Clang, before and now: 100 parts of 8 kinds 8.0 / 5.3, 1000 of 8 kinds 112 / 48, 10000 of 8 kinds 1490 / 530; with 400 kinds
100 parts 7.6 / 11.9, 1000 parts 111 / 131, 10000 parts 1640 / 1820 (slower, to be made faster before 6.0.0). `GPU-TWIN: exempt`: a few thousand
rows whose order the processor needs at once to give the commands.

## The passes of rays

`ray_mirror.fdg`, `ray_smooth.fdg` and `ray_pose.fdg` drive the device through a door; the C++ classes keep their names and copy the settings over. A device
that writes down every call and sometimes refuses one saw the same calls with the same bytes as before (`tests/fledge/ray_passes.cpp`: 700, 1500
and 1200 owners with 6 to 12 frames each). Memory stays the same over 60000 frames. Only the order in which old buffers of one frame are given back differs.

Microseconds of the processor, Clang, before and now, slower ones to be made faster before 6.0.0: a pass of reflections 1.44 / 1.38, taking out the noise
0.19 / 0.91, a pose 0.24 / 3.46, a checked pose 0.14 / 2.05. `GPU-TWIN: exempt`: this code gives the graphics card its work.

## Materials that look the same, models in one buffer

Compared with the C++ before (Clang and GCC): the same answers and numbers for 60000 pairs of materials, the same places in 24000 steps of models that come
and go, with and without `NEMI_GEOMETRY_POOL_RECYCLE`. Digests: tests/fledge/{material_match,pool_page}.cpp.

## What throws the shadow of the sun, draws that are repeated

`sun_sources.fdg`, `selected_draws.fdg` and `ground_triangle.fdg` give what the C++ gave, to the bit, over 6000 envelopes, 3000 pieces of ground, 4000 lists of
figures, 220000 draws of which a third is spoiled, and 40000 triangles. Digest: tests/fledge/sun_sources.cpp. C++ keeps the reading of models and the calls of the card.

Microseconds before and now (Clang, Linux container). **Slower, for the work on speed before 6.0.0:** a box into the envelope 0.0036 / 0.018; the box of 4225
vertices of ground 15 / 29; a level of the ground 0.003 / 0.014; 400 figures with a thing each 25 / 49; the check of a draw 0.006 / 0.019; a triangle 0.067 / 0.092.

| What, µs | GCC before | now | Clang before | now |
|---|---|---|---|---|
| two plain materials | 0.227 | 0.255 | 0.214 | **0.379** |
| two materials of sand | 0.500 | **1.033** | 0.496 | **1.573** |
| the number of a plain one | 0.055 | **0.117** | 0.067 | **0.153** |
| the number of sand | 0.376 | **0.447** | 0.397 | **0.598** |
| a model put in and taken out | 53.0 | 54.2 | 52.4 | 53.9 |

Bold: slower, for the work on speed before 6.0.0 (the rows of a material could be kept from one frame to the next).

## Draws that the graphics card decides

`draw_commands.fdg` sends the records of draws that changed and starts the kernel that writes the commands; `draw_hiding.fdg` divides them by the depth of
the last picture and looks again with that of this one; `depth_chain.fdg` keeps the pictures of depth. The rows live in `engine/render/fledge/GpuCommands.cpp`.
The same calls and bytes as before for 700 owners of 14 frames with refusals, and for 900 lists of things that wait (`tests/fledge/gpu_commands.cpp`).
One fault of the old code is gone: if the memory for commands could not be had after that for records had grown, the next frame took old records for sent.

Making the commands, us, Clang, before and now: 10 records 0.06 / 1.73, 1000 records 4.0 / 6.1, a tenth of them new 9.3 / 10.1, 10000 records 130 / 142 (slower,
to be made faster before 6.0.0). `GPU-TWIN: exempt`: this code gives the graphics card its work.

## Sprites on the graphics card

`sprite_draw.fdg` tells a device the same as the C++ did, call by call: 760000 calls of `tests/fledge/trace_device.h` over 80 batches, also where every 16th thing
fails (tests/fledge/sprite_draw.cpp). `SpriteBatch` keeps the lists of quads, frames that are prepared and the old buffers that wait for the card.
`trace_device.h` is for all code that drives a device: compile the test with the old and the new code, and with `text` set it shows where they part.

**Slower, for the work on speed before 6.0.0:** 1000 uploaded quads in 700 draws 83 / 136 microseconds with a device that only notes (Clang, Linux container);
with the list of a backend a call costs less (gfx.md).

## Lamps on the graphics card

`lamp_draw.fdg` gives a device the same 284000 calls as the C++ did, in 480 games with all qualities, also when things fail and when the device never rests
(tests/fledge/lamp_draw.cpp). `LightSystem` keeps the lists of lamps and lets go of textures. The map of 200 lamps takes 45 microseconds (48 before), their
glows 9.4 (10.1), the block for a shader 0.80 (0.69): that last one is slower, for the work on speed (Clang, Linux container).

## Pages of shadows on the graphics card

`shadow_atlas.fdg`, `shadow_seek.fdg` and `shadow_tiles.fdg` give a device the same calls as the C++ did: 636000 in 200 games with atlases for the sun and for
lamps (tests/fledge/shadow_atlas.cpp), 745000 with whole frames of `SunVirtualShadows` and both feedbacks (tests/fledge/shadow_tiles.cpp), also when things
fail and when the one who draws a page gives up. What a page is, which are wanted and when a page may be read stays with its owners in C++ templates.

**Slower, for the work on speed before 6.0.0** (Clang, Linux container): 256 pages drawn in a frame 841 / 760 microseconds, a frame of `SunVirtualShadows` that
draws 36 pages 26 / 23.

### Owners of the pages

`shadow_owner.fdg` is the atlas with its table and the frames of both kinds of light, `sun_space.fdg` the space of the sun and who may read whose pages,
`shadow_draws.fdg` how the things in a page are drawn (whole, or by leaves of STRATA), `sun_pages.fdg` the casters of a frame and the pages of the sun,
`lamp_pages.fdg` the places of lamps and their pages, `page_rows.fdg` the upload of changed rows of a table. Nobody calls them yet.

Compared with the C++ of 71045111d8 on 1200 random games, with devices that refuse now and then: 4404229 calls of the device, 18496 frames, 215293 pages drawn,
16400 runs by leaves of the sun and 42098 of lamps, 5808 that failed, all with the same calls, numbers and seats. Not measured: speed.

### What a picture asks for

`shadow_asks.fdg` asks with the depth of a picture which pages of the sun and of lamps it needs, keeps the answer for some frames and joins what several views of
one sun ask for. `shadow_sampling.fdg` fills the numbers with which shaders read the atlas. `scene_shadows.fdg` is the whole shadow of the sun for a scene with
shaders of its own and a world without end: two views, one shown and one that is filled, pages of what stands still and what moves over them.

Compared with the C++ of 71045111d8 on 420 random games of each of the three kinds, with devices that refuse now and then: 8040428 calls of the device, 452080 pages
drawn for scenes, 418 changes of the view, 15718942 wishes for the sun and 2527434 for lamps, all the same. One difference by intent: the matrices of lamps that
are not there are zero in the numbers for the shader, which does not read them; C++ had ones on their diagonal. Not measured: speed.

## Groups of triangles and boxes

`mesh_clusters.fdg` divides a model with many triangles into groups and makes a coarser form of each; `Renderer3D` asks once per draw which of them to
draw. A primitive that would need more than four runs of indices is drawn as a whole, and the question ends there. `screen_box.fdg` has the questions
about one box. Before and now: 51200 triangles 340 / 120 ms, choosing 256 groups 40.7 / 36.1 us, 1024 triangles that hide others 78 / 57 us; one box
in the picture 65 / 74 ns, its error 52 / 72 ns, one box behind others 72 / 93 ns: what a single call into the library costs, until the callers are in
Fledge. `GPU-TWIN`: `engine/compute/shaders/clip_box.fdg` for boxes; making the groups is exempt, it happens once when a model is loaded.

## Stones of a picture

`picture_stones.fdg`, before and now: finding the stones of 1024 x 1024 heights 1290 / 720 ms, placing them on a patch of 8 x 8 metres 0.33 / 0.33 ms, a plain
repeat 0.006 / 0.008 ms. `GPU-TWIN: exempt`: it runs when a patch is made.

## Animation

`pose.fdg` plays clips into a pose, places the joints, reaches with legs and arms, and bakes the table for the graphics card; `pose_play.fdg` has the
layers of an animator and their times; `pose_rules.fdg` the motions by rule. `engine/render/Animation.cpp` calls them. `Row` there is
`render::NodePose`, so the library works in the memory of the engine.

A clip plays from one piece of memory, `AnimClip::packed`: `packClip()` makes it, and `Model::finalize()` and the clip sidecar do so for all clips of a
model. Channels with the same times share them, and the place between the keys is looked for once. A copy of a clip starts without this memory, so
that changed keys are never played from old ones; such a clip plays the same, about twice as slow. Code that makes a clip and plays it each frame
calls `packClip()`; so does code that changes keys in place.

60 joints with 180 channels, nanoseconds before and now: a clip 3700 / 2900, added on top 6500 / 5500, a whole animator with two layers and one clip on
top 10300 / 7700, the joints 670 / 770, a leg 540 / 700, the times of an animator 42 / 70, eight rules 400 / 750. A frame of one model is 11.0 / 8.6
microseconds. The last four are slower because of what a call into the library costs; that goes away when the callers are in Fledge too.
A bake of three clips: 710 / 510 microseconds.

Motion matching reads its settings, makes the rows and finds the nearest one in `pose_search.fdg`; `MotionDatabase` keeps the memory. The search takes 16
rows at once, so the compiler makes vectors of the loops with GCC and Clang alike (vectors of the module `simd` are vectors only with Clang). 1200
moments of 21 numbers, microseconds before and now: the set 19100 / 11500, a row 15.4 / 9.8, a search 7.8 / 7.1, an update 2.9 / 2.1, a pose 2.7 / 2.7.
`GPU-TWIN: exempt`: one search has a thousand rows and its answer is needed in the same step.

Rigs: `rig_settings.fdg` reads the settings, `pose_rig.fdg` moves bones, `reach_body.fdg` lets a whole body reach several places, `touch.fdg` plants feet
and keeps capsules out of solids, `surface_walk.fdg` walks on floors, walls and moving things. The classes in `engine/render` keep the compiled settings
and what lasts between two frames; `RigParts.h` has both for the `.cpp` files, and hands the questions of `AnimationEnvironment` to the library. Moves of
bones that follow each other go in one call. Microseconds before and now: eight legs walking 9.7 / 8.3, with capsules 15.8 / 11.0, a body of 60 joints
that reaches two places 182 / 78, one that also touches 127 / 56, twelve moves of bones 9.9 / 7.4. Reading the settings of one walking body, which
happens once, 6.1 / 9.1: they go through text until the callers are in Fledge too. `GPU-TWIN: exempt`: a few characters near the camera, each answer
needed in the same frame.

Controllers: `controller_settings.fdg` makes lists out of the settings, `controller.fdg` goes on from state to state and gives the steps that a pose is
made of: rest, a clip, a mix, a layer. `AnimationController.cpp` keeps the lists and does the steps, one call each, because the clips of a model are not
yet in one list for the library. The pose of a change that another one cuts is kept as it was. Shapes are mixed only if a clip of the model has them.
Nanoseconds before and now, 60 joints, a mix of five clips and an added layer: an update 490 / 480, a pose 16100 / 13200. The settings once: 5.4 / 8.8
microseconds, through text until the callers are in Fledge.

Graphs: `graph_settings.fdg` goes through the settings and gives the host each piece in its order. What belongs to others, a rig, a search, a controller,
an operation or a trait of the host, is made by the host when its place comes; if that throws, the reading stops and the host throws it again.
`graph.fdg` lets all clips of a state go on in one call and says what they tell on the way. `AnimationGraph.cpp` goes through the nodes, because operations
and traits are functions of the host and parameters have names there. Nanoseconds before and now, 60 joints, two clips in step, a layer and a mask: an
update 175 / 223, a pose 8890 / 8360, so a frame 9065 / 8583. The settings once: 6.3 / 9.2 microseconds, through text.
`GPU-TWIN: exempt`, as for rigs.

GCC inlines functions of the generated C only if they are marked, so `tools/fledge/generate.py` marks those that give back a vector, a matrix or another
struct: this made the pose code 1.3 to 2 times as fast.

`GPU-TWIN`: the baked table and the skinning in the shaders are what the graphics card does of this; the pose itself is presentation of single models.
`SIMD`: a turn, a place and a matrix are vectors of 4 that the compiler puts into one register.

## Parts put together, walks, wind

Milliseconds before and now: parts of a model put together 1.85 / 0.92, materials in one draw 8.9 / 1.6, coarser forms 2.49 / 2.43, a piece of a clip
0.048 / 0.013; places for baked light: the key 15.3 / 15.2, writing 19.3 / 18.6, copying and reading 40.5 / 28.6. A file of baked light whose counts are
spoiled is refused; the C++ read outside of its memory.

`engine/render/Walks.cpp` calls the four modules of walks. Microseconds before and now: a file of 600 frames 6230 / 1430, the walk out of it 20400 / 4440,
the whole motion on another body 3020 / 1380, a walk by rule 255 / 164, what a walk is worth 872 / 497, feet held 6.1 / 3.0. The weight of one foot is
0.03 instead of 0.01, a call into the library. A BVH that ends inside of a joint names this joint; the C++ named another word.

`engine/render/WindRig.cpp` calls the modules of the wind. Microseconds before and now, 400 parts: making them 11.8 / 11.4, their table 15.0 / 8.2, reading it back
4.4 / 4.9, one point 0.37 / 0.27, lines for Studio 1208 / 748; 29000 vertices: the nearest part 42200 / 39500, binding 1400 / 1330, parts out of the nodes 360 / 405;
the file of a model 5.4 / 3.2. With Clang: parts out of the nodes 373 / 312, binding 1046 / 1182. A curve or a colour asked for alone costs
a call, 0.02 to 0.03. Different from the C++ before: the JSON of the standard, so no comma before a bracket and no 05.

`GPU-TWIN`: `engine/render/WindRigShader.h` moves the vertices as `wind_rig.offset` does; the rest is work at load time or of a few characters near the camera.

## What is far away

`engine/render/ModelCards.cpp` calls `model_cards.fdg`. Milliseconds before and now: a model as two crossed cards 33.5 / 32.4, a tree out of its skeleton from
8 sides 0.52 / 0.52, a model from 8 sides 580 / 481, with relief 590 / 493, cards cut to the picture 1.33 / 0.73.

`TerraWeaveHorizonModel.cpp` and `TerraWeaveHorizonUpdates.cpp` call the horizon. The host still answers how high its near ground is, corner by corner. Microseconds
before and now, 48 x 48 squares, 64 pieces of near ground, 800 forests: cutting 229 / 129, with the seam 297 / 178, the whole model 1400 / 360; what changed in a
picture of 2048 x 2048 1210 / 1140, in the ground 39 / 30; the winds of all forests by place 632 / 62, out of a field 146 / 44; packing the vertices of forests
that nobody sees 537 / 487, unpacking 699 / 254. With Clang the same way, but packing 463 / 553 and unpacking 197 / 222.
The seam is found again in a list that is in order; a file with another order is put in order first, as the C++ did with its map.

`GPU-TWIN: exempt`: both are made once, when a model is loaded or the eye comes to another region.

## The ground around the eye

`engine/render/GeometryClipmap.cpp` calls `ground_rings.fdg` and `ground_heights.fdg`, `GeometryClipmapCoverage.cpp` calls `ground_cover.fdg`. The pages of heights
lie in one row of numbers that the C++ object owns; Fledge asks the engine only for heights that are not in it. Microseconds before and now, GCC / Clang:

| | GCC | Clang |
| --- | --- | --- |
| plan of 8 squares | 0.161 / 0.123 | 0.091 / 0.102 |
| numbers of 8 squares for the shaders, all at once | 0.80 / 0.52 | 0.72 / 0.53 |
| the same, one call each | 0.89 / 1.28 | 0.72 / 1.31 |
| 1000 blocks, whether they are seen, one call each | 180 / 90 | 71 / 82 |
| heights of 8 squares, all new | 943 / 388 | 762 / 484 |
| heights after 2 m | 27 / 6.6 | 25 / 5.5 |
| 1000 single heights, each on another page | 19 / 37 | 15 / 43 |
| heights with the change to the coarser square | 2004 / 775 | 1818 / 819 |
| cover of 1156 tiles, whole | 131 / 51 | 119 / 55 |
| cover of 1156 tiles, tile by tile | 2782 / 1567 | 2271 / 1558 |
| triangles for the light | 3543 / 2625 | 3181 / 2242 |

The renderer takes the numbers of all squares and the seen part of a row of blocks in one call each (`makeGeometryClipmapLevelUniforms`,
`geometryClipmapVisibleBlocks`). A single height is slower because of the call itself; the frame takes heights in batches.

Differences: a batch of heights that is over its budget is refused before any height is asked for, the C++ had asked for those of the finer squares by then;
the counts of a refused tile-by-tile plan are zero or incomplete, as before, but not the same.

Passes that draw the ground (`land_passes.fdg`): each variant of the shaders has one number and is made once, where the C++ had a member for each. Compared by every
call that a device gets, for 153600 draws: ten passes with every mix of mask, material, sun, wishes for pages, MACRO, lamps, and refusals of the card, after
`tests/geometry_clipmap_gpu_test.cpp`. The order in which variants are made, asked for and destroyed differs; `blockTests` of a draw that the card refused halfway
counts all blocks. Microseconds of the processor for a pass, before and now: depth 0.76 / 0.93, with a mask 0.86 / 1.05, colour 3.05 / 3.22, colour with
a mask 5.29 / 5.45, with MACRO 21.9 / 22.7; key of a still ground 0.25 / 0.24. The 0.2 more are several calls for each pass: one call could return all.

`GPU-TWIN: exempt`: the shaders draw the squares; what is decided here is work of a few microseconds a frame, or asks the world for heights.

## Scans made of soft points

The numbers of a cloud are one list with six parts, which goes to the host once. Gzip is the std `inflate`, zstd the package `zstd`, the order along a
curve `spatial/curve`; the reader of the head of a PLY is the same as for models. `engine/render/splat/SplatImport.cpp` only hands lists over.

Different from the C++ before: a wrong checksum in the gzip of a `.spz` is an error; a file larger than 2 GB is refused, and a cloud has at most
2 147 483 000 numbers, which is 36 million points with all harmonics.

Milliseconds before and now, 100 000 points (glTF 20 000): PLY 66 / 39, PLY as text 112 / 13, `.aspl` 10.9 / 10.9, writing it 113 / 84, the order
42.8 / 10.1, `.spz` 4 25.8 / 25.1, glTF with uneven nodes 18.9 / 19.9. Slower: `.splat` 3.1 / 4.3, `.spz` 3 of random numbers 14.2 / 21.7 (one with
numbers like those of a real scan 58 / 54). With the pull requests of Fledge that are open (79, 83, 86, 87, 92) these two are 3.0 and 15.7.

What a camera sees, the ground and the light are the reference for the shaders `splat_view.fdg` and `splats.fdg` of `engine/compute/shaders`; the equal
keys are sorted in two steps of 8 bits. Milliseconds before and now, 100 000 points: seeing and sorting 16.1 / 13.6, a picture 9.0 / 8.7, how far 5.3 / 5.3.
Slower, all of it done once for a scan: records for the shaders 0.9 / 1.4 (in chunks 1.8 / 2.8), ground 2.1 / 2.4, its mesh 1.4 / 1.5, light 2.3 / 3.5;
with the open pull requests and larger loops without checks 0.7 (1.8), 1.7, 1.4 and 1.8.

`GPU-TWIN: exempt` for the files: they are read once. `SIMD`: the loops over the lists have no checks inside, so the compiler makes vectors of them.

## Models

`engine/render/GltfDress.cpp` keeps what makes pictures for MACRO of a glTF (`MacroNormalBake.h`, `MacroSurfaceGraph.h`), until these are in Fledge. `engine/render/Xml.h` stays until the headers of Studio that read XML use `xml.fdg`.

A reader makes a `Draft` of vertices, triangles, meshes, nodes, materials and movements. `exports/render.fdg` gives it to
`engine/render/ModelFiles.cpp` piece by piece, which makes a `Model` of it until `Model` itself is in Fledge. A reader asks for pictures and
files next to the model through calls (`Host`). A new format needs a file `model_<format>.fdg` with `read`, one line in
`model_files.fdg` and a function in `ModelFiles.cpp`.

Different from the C++ before: numbers in text are decimal, so `0x10` is 0 (PLY and STL took it through `strtod`); a file larger than 2 GB is
refused; an element of a PLY without properties takes no time, whatever its count; a byte 0 in the text of an
MDL is refused (the C++ never came to an end); a VOX whose scene names a shape without models has nothing there (the C++ read outside its memory);
a W3D object on bone 4294967295 is on the first (likewise), and a fault in the file of its tree or of movements names that file.

In glTF a skinned mesh without normals keeps the joints of its vertices (the C++ read them outside of its memory). JSON is read by the standard:
no `//` comments and no comma before a closing bracket; the message about a fault in it is another one. An accessor of 2^30 numbers is refused.

A square of 700 x 700 places as OBJ, 49 MB, milliseconds before and now: 3740 / 532. An STL of 500000 triangles: 83 / 81.
A VOX with a ball of 200 cubes across: 392 / 314. A DAE of 400 x 400 places, 9 MB: 236 / 96.
A GLB of 700 x 700 places, 29 MB: 90 to 97 / 90, with a skin 1590 / 436.

`GPU-TWIN: exempt`: work at load time on files. `SIMD: exempt`: text and small pieces of bytes.

## Models and their pictures on the way to the graphics card

`way` of `image_upload.fdg` says how a picture goes to the card; if that fails, it is asked again and gives the next way. `engine/render/fledge/Uploads.cpp`
does it and keeps what belongs to C++ objects: handles, the alpha that rays read, receipts of what was sent. `ModelResourceCache.h`, `TextureCache.cpp` and
`ModelTextureCache` only own such objects and go with their callers.

PNG and JPEG are still read by `stb_image`. Module `image` of Fledge has the same readers, but its C code lies in the runtime library of the compiler and
the C that Fledge writes for the engine does not have it: a pull request to Fledge has to come first. The same holds for the atlas, the interface, video and bake.

The same as before on 6000 random pictures and 5000 models with a device that refuses at times, 4000 texts of settings, 40000 heads of KTX2
(tests/fledge/model_upload.cpp). Different: of two equal keys in a file of settings the last counts, the first did before; messages about text that is not JSON.
Microseconds before and now: a picture of 1024 x 1024 2000 / 1450, with holes 32900 / 34800, made smaller 1770 / 1120, with its alpha 13800 / 12200;
300 small models 3200 / 3500. The call itself costs 0.4 more per picture.

`GPU-TWIN: exempt` for reading settings and heads; copies of pictures are made once at load. The loops over pixels have no checks inside.

## FBX files

`engine/fledge/model_fbx.fdg` makes the `Draft` of an FBX file of versions 3 to 7.7, as bytes or as text. It took the place of `ModelFbx.cpp` and of the
library ufbx, whose rules it keeps (`third_party/ufbx/LICENSE` stays for that). The way of a file:

| Module | What it makes |
|---|---|
| `fbx_file` | elements with their values and lists |
| `fbx_objects` | objects, properties with their templates, links; versions before 6 and 7 become the same objects |
| `fbx_mesh`, `fbx_curve` | the numbers of meshes, shapes and curves |
| `fbx_scene`, `fbx_space` | who belongs to whom, places of nodes with pivots, axes and units |
| `fbx_skin`, `fbx_shape` | bones and weights, triangles, normals and layers |
| `fbx_looks` | materials and their pictures, with the shaders of 3ds Max, Arnold and glTF |
| `fbx_motion` | layers of movements, put together and turned into keys |

Different from the C++ before:

- With two layers of movements, an object that has no value for a property in the upper layer took the value of the next object that has one: a fault
  of ufbx (the owner of the property was not compared). Now such a layer leaves it alone.
- Damaged files: about 1 of 3000 is read further than before, or refused where it was read in part. A top element of which an element inside
  says a wrong end is read to its own end, and lists are checked in objects that nobody uses too.
- `NEMI_FBX=OFF` refuses FBX files, as `NEMI_OBJ=OFF` does for OBJ; the code stays in the library.
- Lines and curved surfaces (NURBS) are left out as before; their numbers are not checked any more.

Triangles of polygons are cut here and not by `geometry.triangulate`, which picks other ears than the files were seen with until now.

About 60000 random files of versions 3 to 7.7, half of them with wrong values or damaged, gave the same models, messages and warnings as the C++.
Milliseconds before and now (Clang, Linux container): 90000 quads as bytes 410 / 93, as text 453 / 131, a small file 0.07 / 0.09. **Slower, for the
work on speed before 6.0.0:** 600 curves of 300 keys on 100 bones 24.3 / 41 (putting movements together in `fbx_motion.fdg`, which makes a list
for each value and time).

`GPU-TWIN: exempt`: work at load time on files. `SIMD: exempt`: text and small pieces of bytes.

## Trees for shadows in corners, built on the graphics card

`ao_build.fdg` gives the kernels their work, `ao_scratch.fdg` keeps the room they sort in and asks how good trees still are, `ao_meshes.fdg` keeps one tree
of a whole scene (three versions), `ao_regions.fdg` the trees of its parts and one above them. A device gets the same calls as from the C++: 370000 for whole
scenes and 833000 for parts (tests/fledge/ao_trees.cpp, GCC and Clang), also with parts that move, pictures with holes that grow, too little memory, a device
that fails and is lost, and answers that come late or are wrong.

Different from the C++ before: which triangles of a part have holes is compared by a sign of 128 bits and not by the list itself; budgets and fences above
2^63 count as 2^63 - 1.

**Slower, for the work on speed before 6.0.0**, microseconds before and now for a frame of 300 parts in 900 places, one of which moves: GCC 909 / 1136,
Clang 808 / 972 (with ten parts moving 837 / 1016). Most of it is the comparing and copying of rows for each place.

`GPU-TWIN`: these are the twins themselves, the kernels are in `engine/compute/shaders/ao_tree.fdg`. `SIMD: exempt`: lists of commands, no arithmetic on rows.

## Pictures with shadows in corners

`ao_passes.fdg` checks and writes down the passes, `ao_frames.fdg` keeps the room for rays and where rigid things were, `ao_steady.fdg` the pictures before
(four cameras), `ao_ring.fdg` the trees that the processor makes. A device gets the same calls as from the C++: 643000 in 14400 pictures of 120 games, 30000
single passes with a wrong number each, 167000 for trees (tests/fledge/ao_frames.cpp, GCC and Clang). The rows of a tree on the card are not copied any more:
the packet of the maker is kept. Budgets and fences above 2^63 count as 2^63 - 1.

Microseconds before and now, with a device that does nothing: a tree of 50000 boxes and 100000 triangles with one change GCC 1011 / 1463, Clang 1255 / 627.
**Slower, for the work on speed before 6.0.0:** the calls of one picture 1.3 / 2.6 (Clang 1.4 / 2.4), GCC with the tree above.

`GPU-TWIN`: `engine/compute/shaders/ao_screen.fdg`, `ao_trace.fdg`. `SIMD: exempt`: a few numbers for each call.

## Shadows in corners with ray tracing hardware

`ao_hardware.fdg` copies the models of a scene for the card, has it build one tree for each model and one for the scene, uses them again while nothing
moves, and lets go of them when the card is done. `ao_ahead.fdg` runs the hardware ahead of the software, reads back how often the two agree, and tries
which is faster. A device gets the same calls as from the C++: 859000 in 16000 pictures of 320 games, 455000 in 20000 single passes, 85000 in 40000
pictures of trials (tests/fledge/ao_hardware.cpp, GCC and Clang). The device there only says that it has the hardware; no real one was used.

Microseconds before and now, a scene of 43 models that is new in every tenth picture: GCC 21 / 16, Clang 15 / 16.

`GPU-TWIN`: the passes of the card itself. `SIMD: exempt`: lists of commands.

## Light from several kinds of rays

`mixed_screen.fdg` makes the depth smaller level by level into one picture, lets rays along the screen run through it, takes the colour of the scene where
they end and puts that over the light; it keeps the pictures of up to 32 cameras. `mixed_rays.fdg` asks the screen, ray tracing hardware and fields about the
same rays, makes one answer of the four, and draws shadows in corners with hardware alone. A device gets the same calls as from the C++: 1060000 for
30000 pictures of 500 games, 459000 for 24000 pictures with corners, 524000 in 60000 single steps (tests/fledge/mixed_light.cpp, GCC and Clang).
Where the picture that is written is also the depth or the surface, nothing is begun; the C++ began a kernel and ended it without work.

**Slower, for the work on speed before 6.0.0**, microseconds before and now: the calls of one picture along the screen GCC 5.1 / 5.7, Clang 4.6 / 5.7 to 8.8;
shadows in corners GCC 1.2 / 1.7, Clang 1.0 / 2.0.

`GPU-TWIN`: `engine/compute/shaders/mixed_screen.fdg`, `depth_levels.fdg`, `mixed_rays.fdg`, `ao_screen.fdg`. `SIMD: exempt`: a few numbers for each call.

## Shadows in corners for a whole scene

`ao_policy.fdg` says which settings make sense, how small the picture of the rays has to be to fit the budget, and tells about a picture in one line of
text. `ao_capture.fdg` takes each thing as it is drawn, keeps every shape once, and knows from the picture before what is still the same and where things
have moved. `ao_sources.fdg` finds the triangles and holes of a model in the buffers of the card. The answers are those of the C++: 100000 settings, 20000
lines of text, 30000 materials and buffers, 9600 pictures of 160 games with up to 11 cameras, wrong things and a card that fails, and 6000 trees made by the
processor (tests/fledge/ao_capture.cpp, GCC and Clang). Buffers of poses that are no longer used may go in another order.

`HybridAoSceneHost.h` still passes settings from one C++ class to another. It goes with `LumaHost.h`.

**Slower, for the work on speed before 6.0.0**, microseconds before and now: begin a picture GCC 2.1 / 5.0, Clang 1.7 / 4.7; a thing GCC 0.66 / 0.73,
Clang 0.37 / 0.60; a plan 0.03 / 0.07. A scene of 400 things takes as long as before: 98 / 94 to 106 with Clang.

`CPU-ONLY`: lists with an entry for each thing drawn. The rays themselves have their kernels.

## Direct light of lamps on the whole screen

`luma_screen.fdg` holds the state: which lamps, which triangles, which picture was good last, and what is on its way. `shadow_packet.fdg` packs the maps of
lamps and checks that nothing in the packet was changed. `luma_send.fdg` keeps what the card still reads. The calls of the card are those of the C++: 400
games of 40 frames on Metal, Vulkan and GLES, the same with a card that fails, 520 games with maps of lamps, 440 with trees
(tests/fledge/luma_screen.cpp, GCC and Clang). Nothing is slower: a frame 22 / 1 microseconds, 8000 triangles that did not change 890 / 210, maps of 388
lamps 32 / 21.

### The layer

`luma_owner.fdg` holds what `LumaScreen.cpp` and `LumaSend.cpp` hold, `luma_layer.fdg` the direct light half of `LumaWeavePostProcess.h`. **Moved, waits for the
switch**: no C functions; `LumaWeavePostProcess.h` goes with the C++ of the renderer. In 800 random games of 60 frames, half of them with a card that fails, the
calls of the card and all answers are those of the old class, GCC and Clang (13374 frames lit, 803 with maps of lamps, 961 of checked surfaces only). Not in the
comparison: trees made by the card, and what the layer only hands on to the effects behind it.

`GPU-TWIN`: the LUMA kernels in `engine/compute/shaders`. `SIMD: exempt`: a few numbers for each call.

### Shadows in corners

`ao_scene.fdg` says what a request, a tree and a picture are and which are good. `ao_owners.fdg` holds what the C++ around the `ao_*` files holds: kernels, trees
of the processor and of the card, pictures of before, movement, the hardware and the times. `ao_layer.fdg` is the other half of `LumaWeavePostProcess.h`: a
request before the frame, the tree when the renderer has one, the choice of who traces, the picture. They call the `ao_*` modules directly. In 480 random games
of 80 frames, half of them with a card that fails, the calls of the card and all answers are those of the old class, GCC and Clang (26860 pictures by the
software, 736 by the hardware, 1392 with a history, 361 where the hardware checks the software, 88 where it goes ahead). Not in the comparison: `mix_light`
(the light of mixed rays put into the picture; its parts are compared in `mixed_screen.fdg`) and exceptions of the C++.

`GPU-TWIN`: the ambient occlusion kernels in `engine/compute/shaders`. `SIMD: exempt`: a few numbers for each call.

### Grids of probes on the card

`probe_rooms.fdg` drives the kernels of light probes: one grid, grids in grids, the views that have them, the share of rays of a frame. In 600 random games of
400 steps, half of them with a card that fails, the calls of the card and all answers are those of the C++, GCC and Clang (5959 pictures of light, 262 moves
of a grid, 661 views lit).

`GPU-TWIN`: `engine/compute/shaders/probe_light.fdg`. `SIMD: exempt`: a few numbers for each call.

### Fine relief that rays follow

`relief_heights.fdg` has the pictures of heights: made from normals before the model is on the card or later, whether they still belong to the normals,
which ones the card shows, the numbers for the shader, what stays here for rays of light. `relief_models.fdg` makes heights, normals and rays from a graph, says
which draws may use them, finds flat pieces, patches and clusters of a model again and keeps the texts for the shaders. `relief_frame.fdg` has a frame:
whether it shows the same surfaces as the one before, their lists for `relief_history.fdg` and `relief_pixels.fdg`, the plans of pixels, what a view may spend
on rays, drawing with 2 or 4 pixels along each side. `snow_coat.fdg` is snow on a material, `texture_run.fdg` draws a whole graph of textures here.

Compared with the C++ on random and spoiled input: 20,000 models with pictures, 20,000 frames and coats, 6,000 graphs of relief, 8,000 models with
clusters, 12,000 pairs of frames with surfaces, 2,000 graphs of textures, 48 texts of shaders. All the same. Not tried: a real card. Not measured: speed.

Differences: a program has one graphics card, so nothing asks which one a picture is on. A model that draws parts of another one points to it (`of`) and has
no copies of its pictures. A surface whose shader steps are those of another graph cannot be written down any more.

`GPU-TWIN`: the shaders of MACRO rays. `SIMD: exempt`: a few numbers for each surface.
### The owner of LUMA

`luma_host.fdg` holds what `LumaHost.h` holds, `luma_view.fdg` joins `luma_layer.fdg` and `ao_layer.fdg` as `LumaWeavePostProcess.h` did. In 600 random games of
50 frames, each also with a card that fails, the calls of the card, the answers and the texts of errors are those of the C++, GCC and Clang (2836 starts, 2152
refused blocks or meshes, 29012 pictures lit, 1180 with mixed light). Up to four triangles are one leaf; their order in it was that of `nth_element` and is now that
of `ray_tree.fdg`: the test sorts them, light does not depend on it.

`CPU-ONLY`: choices and lists for the card. `SIMD: exempt`: a few numbers for each call.

### How a scene is lit

`lighting_settings.fdg` reads and changes the settings: 40000 random documents, a fifth of them wrong, give the same documents and errors as before.
`ao_host.fdg` asks for shadows in corners before anything is drawn and tells what became of it: in 480 random games of 80 views, half of them with a card that
fails, its asks, the calls of the card and its texts are those of the C++, GCC and Clang (10757 views got their shadows, 314 with the picture before, 130 with the
hardware going ahead). `lighting_host.fdg` puts these and `gi_host.fdg`, `luma_host.fdg` together; what it gives to the light from walls was compared too, the
order of its few calls was only read. An exception of the C++ allocator had its own text, "view setup failed"; there is none now.

`CPU-ONLY`: a small document and a few choices for each picture. `SIMD: exempt`: the same.

### What throws shadows for rays

`cast_draw.fdg` turns a draw into the triangles that the card would draw, or refuses it; `cast_holes.fdg` keeps the proof that the pictures of a material are
those on the card; `cast_roster.fdg` is the list of one submission. In 3000 random games (some 40000 calls: draws, triangles of owners, groups, changes of models
and pictures in between) the answers, triangles, covers and counted work are those of the C++, GCC and Clang. Among them were 1587 accepted draws, 56 masks that
were cut, 323 that are looked up, 20 rigs, 163 triangles with grains and 80 with relief, 233 choices of groups. Different on purpose: a list that has been refused
answers `is_host_now` with whatever it saw last; `is_now` is false for it, as before.
A body that the card bends comes from a `Bender`, which the passes of rays give (`RtDeformCasterSource.h`); this way and `hear_posed` were only read, not compared.
Origins are whole centimetres of 32 bits, before of 64.

`GPU-TWIN`: `gi_movers.fdg` makes the triangles that only the card knows. `SIMD`: the vertices in `moved_vertices.fdg`; lists and choices are exempt.

### The small rest of LUMA

`luma_kernels.fdg` answers by name (`"ao_screen.ask"`) which program a card gets; a renderer gives the texts (`LumaTexts`). 4000 random cards with
79 programs each: the same ones are made, with the same texts, 183,860 times yes and 132,140 times no.

`cast_seen.fdg` and `lamp_sources.fdg`: 8000 random scenes with draws, settings and cards that change, 2286 sealed pictures with 120 rays each and up
to eight lamps: every number is the same. After a refusal the count of work can differ, because checks come in another order; nobody reads it then.

`ao_pages.fdg` keeps covers of pictures (64 MB in all) and their pages. A cover has a number that is never given again, where the C++ compared
addresses of shared objects; whoever has a cover gives it back with `drop`. 4000 random games with 19,673 covers and 11,181 pages, also with full
memory: the same.

`cast_strata.fdg` only asks `strata_drawn.fdg` and passes on to `cast_draw.fdg`. It was read against the C++, not compared by a run.

All were run with GCC and Clang.
## A model with all its parts

`whole_model.fdg` holds what the renderer draws (`drawn_model.fdg`) and beside it what only loading and authors need: vertices, names, places of nodes, moves of
shapes, clips, pictures. Lists with one entry for each node, mesh, material and picture have the same numbers in both. A file gives a `model_draft.Draft`;
`take` makes a model of it, `finish` puts right the order of the nodes, places at rest and boxes after any change.

`whole_merge.fdg` puts parts together: draws of materials that differ only in colour, one draw for the shadows of solid parts, all parts of one material of a model
that nothing moves. `whole_cards.fdg` adds two crossed cards for far away. `GPU-TWIN: exempt`: once for each model when it is loaded.

Compared with `Model::finalize`, `prepareMaterialBatches`, `prepareShadowBatches`, `mergeStaticPrimitives` and `appendStaticImpostorLod` of 71045111d8 on 32600 random
models, spoiled ones too: 46 million numbers, all names and all errors the same. One difference by intent: a mesh that keeps its node when others are merged loses a
shadow draw that was made before. The C++ keeps the place of its triangles in the old list, which draws wrong ones; nothing in the engine calls it in that order.

## Models of trees

`whole_trees.fdg` makes models of trees with three levels of detail: by the recipe of a profile, one node for each branch, one mesh of all branches, grown towards the
light with pictures of real shoots, bare, and as a row of ages that are blended. Pictures of leaves and bark are painted once for all trees that share a `Paints`: who
loads a place keeps one, there is no hidden store. `whole_tree_cards.fdg` makes what stands for a tree far away: one card out of its skeleton, or cards of wood and
leaves with 4, 8 or 16 views, drawn from the near model, with relief if wanted, and cut to what they show. `GPU-TWIN: exempt`: once for each kind of tree.

Compared with `TreeModel.cpp` and `ModelCards.cpp` of 71045111d8 on about 6000 random trees, wrong settings too: 230 million numbers, the pixels of all pictures, names
and errors the same. To measure at the end: the C++ paints the four shoots of a leaf picture on four threads, here they are painted one after the other.

## Ready, waits for its callers

The code is in Fledge and gives what the C++ gives; the C++ stays until nobody includes it.

- `engine/render/Animation.cpp`: `skeleton.fdg`, `anim_play.fdg`
- `engine/render/Animation.h`: `skeleton.fdg`, `anim_play.fdg`
- `engine/render/AnimationContacts.cpp`: `anim_rig.fdg`
- `engine/render/AnimationContacts.h`: `anim_rig.fdg`
- `engine/render/AnimationController.cpp`: `anim_control.fdg`
- `engine/render/AnimationController.h`: `anim_control.fdg`
- `engine/render/AnimationGraph.cpp`: `anim_graph.fdg`, `anim_trial.fdg`
- `engine/render/AnimationGraph.h`: `anim_graph.fdg`, `anim_trial.fdg`
- `engine/render/AnimationMotion.cpp`: `anim_search.fdg`
- `engine/render/AnimationMotion.h`: `anim_search.fdg`
- `engine/render/AnimationRig.cpp`: `anim_rig.fdg`
- `engine/render/AnimationRig.h`: `anim_rig.fdg`
- `engine/render/DynamicGiHost.h`: `gi_host.fdg`
- `engine/render/FullBodyIK.cpp`: `anim_rig.fdg`
- `engine/render/FullBodyIK.h`: `anim_rig.fdg`
- `engine/render/GiAttention.h`: `gi_queue.fdg`
- `engine/render/GiChunkedGeometry.h`: `gi_world.fdg`
- `engine/render/GiCpuAlphaImage.h`: `gi_holes.fdg`
- `engine/render/GiCpuAlphaVisibility.h`: `gi_holes.fdg`
- `engine/render/GiCpuTraceBudget.h`: `gi_queue.fdg`
- `engine/render/GiDynamicProbeReference.h`: `gi_probes.fdg`
- `engine/render/GiDynamicProbeTexture.h`: `gi_probes.fdg`
- `engine/render/GiGeometryScene.h`: `gi_world.fdg`
- `engine/render/GiGpuCasterRefitMetal.h`: `gi_movers.fdg`
- `engine/render/GiGpuCasterStatus.h`: `gi_movers.fdg`
- `engine/render/GiGpuCasterStatusTail.h`: `gi_movers.fdg`
- `engine/render/GiGpuCasterTriangleBudget.h`: `gi_movers.fdg`
- `engine/render/GiGpuChunkBvhCache.h`: `gi_world.fdg`
- `engine/render/GiGpuClusterCasterBatch.h`: `gi_movers.fdg`
- `engine/render/GiGpuDeformedCasterBatch.h`: `gi_movers.fdg`
- `engine/render/GiGpuPagedBvhArena.h`: `gi_world.fdg`
- `engine/render/GiGpuPagedCasterPacket.h`: `gi_world.fdg`
- `engine/render/GiGpuResidencyPlanner.h`: `gi_world.fdg`
- `engine/render/GiGpuSmallScene.h`: `gi_frames.fdg`
- `engine/render/GiMainCpuBridge.h`: `gi_probes.fdg`
- `engine/render/GiMainGpuBridge.h`: `gi_frames.fdg`
- `engine/render/GiTextureBudget.h`: `gi_frames.fdg`
- `engine/render/GiTraceGeometry.h`: `gi_world.fdg`
- `engine/render/GiUpdateScheduler.h`: `gi_queue.fdg`
- `engine/render/GiWorldDirtyAccumulator.h`: `gi_queue.fdg`
- `engine/render/GpuResourceRetirement.h`: `gpu_owned.fdg`
- `engine/render/HybridAoReactiveHistory.h`: `ao_scene.fdg`
- `engine/render/HybridAoReceiverRegion.h`: `ao_scene.fdg`
- `engine/render/HybridAoSceneHost.h`: `ao_host.fdg`
- `engine/render/HybridAoScenePolicy.h`: `ao_scene.fdg`
- `engine/render/LumaCasterDrawRoute.h`: `cast_roster.fdg`
- `engine/render/LumaCheckedViewDemand.h`: `luma_layer.fdg`
- `engine/render/LumaCpuAlphaDrawCapture.h`: `cast_seen.fdg`
- `engine/render/LumaHost.h`: `luma_host.fdg`
- `engine/render/LumaLightChoreography.h`: `moving_lamps.fdg`
- `engine/render/LumaMixedCasterRoster.h`: `cast_roster.fdg`
- `engine/render/LumaMixedSceneOwners.h`: `cast_owners.fdg`
- `engine/render/LumaModelDrawCasterSource.h`: `cast_draw.fdg`
- `engine/render/LumaRigidModelCasterSource.h`: `cast_draw.fdg`
- `engine/render/LumaSceneCasters.h`: `cast_holes.fdg`
- `engine/render/LumaScreen.cpp`: `luma_screen.fdg`
- `engine/render/LumaStrataCasterSource.h`: `cast_strata.fdg`
- `engine/render/LumaWeaveAdaptiveBudget.h`: `luma_lights.fdg`
- `engine/render/LumaWeaveAoMotionRaster.h`: `ao_scene.fdg`
- `engine/render/LumaWeaveClusters.h`: `lamp_cells.fdg`
- `engine/render/LumaWeaveDdgiAdaptiveBudget.h`: `probe_grids.fdg`
- `engine/render/LumaWeaveDdgiAtlas.h`: `probe_grids.fdg`
- `engine/render/LumaWeaveDdgiCascadeCompose.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiCascadeRuntime.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiCascades.h`: `probe_grids.fdg`
- `engine/render/LumaWeaveDdgiHistoryResources.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiHost.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiIrradiance.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiIrradianceDispatch.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiMetadata.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiPbrResolve.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiRays.h`: `probe_grids.fdg`
- `engine/render/LumaWeaveDdgiSampleDispatch.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiSamplePass.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiScroll.h`: `probe_grids.fdg`
- `engine/render/LumaWeaveDdgiScrollDispatch.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiTemporal.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiTemporalDispatch.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiViewRegistry.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiVisibility.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiVisibilityDispatch.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDdgiVolume.h`: `probe_grids.fdg`
- `engine/render/LumaWeaveDdgiVolumeRuntime.h`: `probe_rooms.fdg`
- `engine/render/LumaWeaveDirectReference.h`: `luma_lights.fdg`
- `engine/render/LumaWeaveGpuPacket.h`: `luma_lights.fdg`
- `engine/render/LumaWeaveHybridAoAlphaAbi.h`: `ao_pages.fdg`
- `engine/render/LumaWeaveHybridAoAlphaGather.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoAlphaRegistry.h`: `ao_pages.fdg`
- `engine/render/LumaWeaveHybridAoAutoAlphaAtlas.h`: `ao_pages.fdg`
- `engine/render/LumaWeaveHybridAoComposite.h`: `ao_scene.fdg`
- `engine/render/LumaWeaveHybridAoComputeBackend.h`: `ao_scene.fdg`
- `engine/render/LumaWeaveHybridAoGeometryCooker.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoGeometryRing.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoGpuBuild.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoGpuGeometryOwner.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoGpuMorton.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoGpuSources.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoInstanceAbi.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoInstanceBuild.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoMortonScratch.h`: `ao_build.fdg`
- `engine/render/LumaWeaveHybridAoNativeAssist.h`: `ao_hardware.fdg`
- `engine/render/LumaWeaveHybridAoNativeAssistAdaptive.h`: `ao_hardware.fdg`
- `engine/render/LumaWeaveHybridAoNativeDiagnostic.h`: `ao_hardware.fdg`
- `engine/render/LumaWeaveHybridAoNativeOpaqueOwner.h`: `ao_hardware.fdg`
- `engine/render/LumaWeaveHybridAoNativeOpaquePlan.h`: `ao_hardware.fdg`
- `engine/render/LumaWeaveHybridAoNativeOpaqueValidity.h`: `ao_hardware.fdg`
- `engine/render/LumaWeaveHybridAoOwner.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoPoseHistoryBounds.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAoQuality.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAoRays.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAoReceivers.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAoRegionalArena.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoRegionalOwner.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoRendererCapture.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoRigidMotion.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAoSoftwareOwner.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoSoftwarePublication.h`: `ao_owners.fdg`
- `engine/render/LumaWeaveHybridAoSoftwareTrace.h`: `ao_scene.fdg`
- `engine/render/LumaWeaveHybridAoTemporal.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAoWeighted.h`: `ao_passes.fdg`
- `engine/render/LumaWeaveHybridAtlas.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridAtlasPack.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridBackendPolicy.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridCompactAtlas.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridComposite.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridCompositeBridge.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridCoordinator.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridDepthDispatch.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridDepthPass.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridDepthResources.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridDepthScratch.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridEvidenceConvert.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridEvidenceFusion.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridFusedDispatch.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridHost.h`: `luma_host.fdg`
- `engine/render/LumaWeaveHybridLightingDispatch.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridNativeAoFrame.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridNativeBatch.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridNativeRuntime.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridRadianceQuery.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridResolution.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridResolutionGovernor.h`: `mixed_plan.fdg`
- `engine/render/LumaWeaveHybridResolve.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridSdfBvh.h`: `distance_tree.fdg`
- `engine/render/LumaWeaveHybridSdfBvhController.h`: `distance_tree.fdg`
- `engine/render/LumaWeaveHybridSdfBvhUpload.h`: `distance_tree.fdg`
- `engine/render/LumaWeaveHybridSdfGpuGenerate.h`: `distance_tree.fdg`
- `engine/render/LumaWeaveHybridSdfTriangle.h`: `distance_tree.fdg`
- `engine/render/LumaWeaveHybridStreamingDepth.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveHybridTraceFrame.h`: `mixed_rays.fdg`
- `engine/render/LumaWeaveHybridViewRuntime.h`: `mixed_screen.fdg`
- `engine/render/LumaWeaveLights.h`: `lamp_cells.fdg`
- `engine/render/LumaWeaveMobileFallback.h`: `luma_lights.fdg`
- `engine/render/LumaWeavePagedGeometryUpload.h`: `luma_send.fdg`
- `engine/render/LumaWeavePostProcess.h`: `ao_layer.fdg`
- `engine/render/LumaWeaveQuality.h`: `luma_lights.fdg`
- `engine/render/LumaWeaveScreenMetal.h`: `luma_screen.fdg`
- `engine/render/LumaWeaveShadowDiagnostics.h`: `luma_send.fdg`
- `engine/render/LumaWeaveShadowGpuPacket.h`: `shadow_packet.fdg`
- `engine/render/LumaWeaveShadowGpuUpload.h`: `luma_send.fdg`
- `engine/render/LumaWeaveTextureRetirement.h`: `luma_send.fdg`
- `engine/render/Macro.cpp`: `macro_plan.fdg`
- `engine/render/Macro.h`: `macro_plan.fdg`
- `engine/render/MacroAdaptiveReplay.h`: `macro_tiles.fdg`
- `engine/render/MacroAnalytic.h`: `macro_optics.fdg`
- `engine/render/MacroAppearance.cpp`: `macro_look.fdg`
- `engine/render/MacroAppearance.h`: `macro_look.fdg`
- `engine/render/MacroAppearanceShared.h`: `macro_look.fdg`
- `engine/render/MacroBoundedReliefSearch.h`: `relief_rays.fdg`
- `engine/render/MacroCoating.h`: `macro_optics.fdg`
- `engine/render/MacroCombinedReliefRay.h`: `relief_rays.fdg`
- `engine/render/MacroComposite.h`: `relief_rays.fdg`
- `engine/render/MacroCrystal.h`: `crystal.fdg`
- `engine/render/MacroFlat.h`: `macro_profile.fdg`
- `engine/render/MacroFocus.cpp`: `lens_focus.fdg`
- `engine/render/MacroFocus.h`: `lens_focus.fdg`
- `engine/render/MacroFrustumEstimate.h`: `grain_count.fdg`
- `engine/render/MacroGpuScreen.cpp`: `macro_tiles.fdg`
- `engine/render/MacroGpuScreen.h`: `macro_tiles.fdg`
- `engine/render/MacroGrains.cpp`: `grain_rays.fdg`
- `engine/render/MacroHistoryProgram.h`: `relief_models.fdg`
- `engine/render/MacroMaterial.h`: `relief_heights.fdg`
- `engine/render/MacroMaterialAuthoring.h`: `relief_heights.fdg`
- `engine/render/MacroMaterialBlock.h`: `macro_profile.fdg`
- `engine/render/MacroMicroOptics.h`: `macro_optics.fdg`
- `engine/render/MacroMicroShadow.h`: `macro_optics.fdg`
- `engine/render/MacroMicrofacet.h`: `macro_optics.fdg`
- `engine/render/MacroNormal.cpp`: `macro_relief.fdg`
- `engine/render/MacroNormal.h`: `macro_relief.fdg`
- `engine/render/MacroNormalBake.h`: `relief_heights.fdg`
- `engine/render/MacroOptics.cpp`: `macro_optics.fdg`
- `engine/render/MacroProfile.cpp`: `macro_profile.fdg`
- `engine/render/MacroProjectedDetail.h`: `screen_needs.fdg`
- `engine/render/MacroRasterSampling.h`: `relief_frame.fdg`
- `engine/render/MacroRayGrainVisibility.h`: `grain_rays.fdg`
- `engine/render/MacroRayReliefVisibility.h`: `relief_rays.fdg`
- `engine/render/MacroRays.h`: `relief_rays.fdg`
- `engine/render/MacroReliefGpu.h`: `relief_heights.fdg`
- `engine/render/MacroReliefRay.h`: `relief_rays.fdg`
- `engine/render/MacroReliefRays.cpp`: `relief_rays.fdg`
- `engine/render/MacroReliefVisibility.h`: `relief_rays.fdg`
- `engine/render/MacroReplayFairness.h`: `macro_tiles.fdg`
- `engine/render/MacroResidentNormalBake.h`: `relief_heights.fdg`
- `engine/render/MacroResidualReliefRay.h`: `relief_rays.fdg`
- `engine/render/MacroRigidMotion.h`: `relief_frame.fdg`
- `engine/render/MacroScreen.cpp`: `macro_screen.fdg`
- `engine/render/MacroScreen.h`: `macro_screen.fdg`
- `engine/render/MacroScreenDemand.h`: `macro_tiles.fdg`
- `engine/render/MacroScreenNeeds.cpp`: `screen_needs.fdg`
- `engine/render/MacroScreenResolve.h`: `macro_screen.fdg`
- `engine/render/MacroScreenTiles.cpp`: `screen_tiles.fdg`
- `engine/render/MacroScreenTiles.h`: `macro_tiles.fdg`
- `engine/render/MacroSelectedCommands.h`: `selected_draws.fdg`
- `engine/render/MacroSnowDepthCoating.h`: `snow_coat.fdg`
- `engine/render/MacroSnowOpticalWeight.h`: `snow_coat.fdg`
- `engine/render/MacroSnowpackBridge.h`: `snow_coat.fdg`
- `engine/render/MacroSurface.cpp`: `macro_surface.fdg`
- `engine/render/MacroSurface.h`: `macro_surface.fdg`
- `engine/render/MacroSurfaceGraph.h`: `relief_models.fdg`
- `engine/render/MacroSurfaceGraphMetric.h`: `relief_graph.fdg`
- `engine/render/MacroSurfaceRayBinding.h`: `relief_models.fdg`
- `engine/render/MacroSurfaceRayCalls.h`: `relief_history.fdg`
- `engine/render/MacroSurfaceRayClusterHistory.h`: `relief_history.fdg`
- `engine/render/MacroSurfaceRayClusterIndices.h`: `relief_pieces.fdg`
- `engine/render/MacroSurfaceRayHistory.cpp`: `relief_frame.fdg`
- `engine/render/MacroSurfaceRayHistory.h`: `relief_frame.fdg`
- `engine/render/MacroSurfaceRayPieces.cpp`: `relief_pieces.fdg`
- `engine/render/MacroSurfaceRayPlanarModel.h`: `relief_models.fdg`
- `engine/render/MacroSurfaceRayPlanarReplay.h`: `relief_pixels.fdg`
- `engine/render/MacroSurfaceRayPlanarResolve.h`: `relief_pixels.fdg`
- `engine/render/MacroSurfaceRayPlanarSchedule.h`: `relief_budget.fdg`
- `engine/render/MacroSurfaceRayProgram.h`: `relief_graph.fdg`
- `engine/render/MacroSurfaceRayRasterBudget.h`: `relief_frame.fdg`
- `engine/render/MacroSurfaceRayReintersection.h`: `relief_graph.fdg`
- `engine/render/MacroSurfaceRaySources.h`: `relief_models.fdg`
- `engine/render/MacroSurfaceRayStrataProof.h`: `relief_models.fdg`
- `engine/render/MacroSurfaceRayText.h`: `relief_graph.fdg`
- `engine/render/MacroSurfaceRayTransition.h`: `relief_graph.fdg`
- `engine/render/MacroSurfaceRayTriangleLargeBudget.h`: `relief_budget.fdg`
- `engine/render/MacroSurfaceRayTriangleLargeResolve.h`: `relief_pixels.fdg`
- `engine/render/MacroSurfaceRayTriangleReplay.h`: `relief_pixels.fdg`
- `engine/render/MacroSurfaceRayTriangleResolve.h`: `relief_pixels.fdg`
- `engine/render/MacroSurfaceRayVirtualBvh.h`: `relief_pieces.fdg`
- `engine/render/MacroSurfaceRayVirtualPage.h`: `relief_pieces.fdg`
- `engine/render/MacroSurfaceRays.cpp`: `relief_graph.fdg`
- `engine/render/MacroTemporalReceivers.h`: `relief_frame.fdg`
- `engine/render/MacroTemporalStamp.h`: `relief_frame.fdg`
- `engine/render/MacroTileCapture.h`: `macro_sites.fdg`
- `engine/render/MacroTileComposition.h`: `macro_sites.fdg`
- `engine/render/MacroTileFeather.h`: `macro_sites.fdg`
- `engine/render/MacroTileModel.h`: `macro_tiles.fdg`
- `engine/render/MacroTileReplay.h`: `macro_tiles.fdg`
- `engine/render/MacroTileScratchPool.h`: `macro_tiles.fdg`
- `engine/render/MacroTileScratchPool.h`: `macro_tiles.fdg`ue.fdg`
- `engine/render/MacroUploadedRelief.h`: `relief_heights.fdg`
- `engine/render/MacroVirtualPoints.cpp`: `macro_points.fdg`
- `engine/render/MacroVirtualPoints.h`: `macro_points.fdg`
- `engine/render/ModelAlphaCoverage.h`: `ao_pages.fdg`
- `engine/render/ModelAlphaSpatialCoverage.h`: `ao_pages.fdg`
- `engine/render/ModelCheckedAlphaDrawSidecars.h`: `cast_holes.fdg`
- `engine/render/ModelCheckedNearestCutout.h`: `cast_holes.fdg`
- `engine/render/ModelCheckedPackedWindRig.h`: `cast_holes.fdg`
- `engine/render/ModelClips.cpp`: `clip_sidecar.fdg`, `skeleton.fdg`
- `engine/render/ModelClips.h`: `clip_sidecar.fdg`, `skeleton.fdg`
- `engine/render/ModelCpuPosePrimitive.h`: `cast_draw.fdg`
- `engine/render/RenderLightingRuntime.h`: `lighting_host.fdg`
- `engine/render/RenderLightingSettings.h`: `lighting_settings.fdg`
- `engine/render/ShadowPageCards.h`: `shadow_seek.fdg`
- `engine/render/SunShadowAudience.h`: `sun_space.fdg`
- `engine/render/SunShadowCasterPages.h`: `sun_pages.fdg`
- `engine/render/SunShadowClipmap.h`: `shadow_owner.fdg`
- `engine/render/SunShadowDepthAtlas.h`: `shadow_owner.fdg`
- `engine/render/SunShadowProjection.h`: `sun_space.fdg`
- `engine/render/SunShadowReceiverFeedback.h`: `shadow_asks.fdg`
- `engine/render/SunShadowSampling.h`: `shadow_sampling.fdg`
- `engine/render/SunShadowStrataLeaves.h`: `shadow_draws.fdg`
- `engine/render/SunVirtualShadows.h`: `scene_shadows.fdg`
- `engine/render/SurfaceLocomotion.cpp`: `anim_rig.fdg`
- `engine/render/SurfaceLocomotion.h`: `anim_rig.fdg`
- `engine/render/VirtualShadowDepthAtlas.h`: `shadow_owner.fdg`
- `engine/render/VirtualShadowHostSettings.h`: `luma_host.fdg`
- `engine/render/VirtualShadowLegacyGroundDemand.h`: `lamp_shadow.fdg`
- `engine/render/VirtualShadowLightRegistry.h`: `lamp_pages.fdg`
- `engine/render/VirtualShadowLocalCasterPages.h`: `lamp_pages.fdg`
- `engine/render/VirtualShadowLocalFeedback.h`: `shadow_asks.fdg`
- `engine/render/VirtualShadowLocalPages.h`: `lamp_pages.fdg`
- `engine/render/VirtualShadowLocalProjection.h`: `lamp_shadow.fdg`
- `engine/render/VirtualShadowLocalRaster.h`: `lamp_pages.fdg`
- `engine/render/VirtualShadowLocalSampling.h`: `shadow_sampling.fdg`
- `engine/render/VirtualShadowPageCache.h`: `shadow_owner.fdg`
- `engine/render/graph/GraphExecutionProfile.h`: `anim_graph.fdg`
- `engine/render/VirtualShadowHostSettings.h`: `luma_host.fdg`
- `engine/render/BvhWalkCycle.h`: `walk_clips.fdg`
- `engine/render/BvhWalkRetarget.h`: `walk_clips.fdg`
- `engine/render/CameraDirector.h`: `world_cameras.fdg`
- `engine/render/CameraRig.h`: `world_cameras.fdg`
- `engine/render/EcsCameraRender.h`: `world_cameras.fdg`
- `engine/render/StaticSurfaceHistory.h`: `surface_history.fdg`
- `engine/render/WalkCycleGenerator.h`: `walk_clips.fdg`
- `engine/render/WalkLoopQuality.h`: `walk_clips.fdg`
- `engine/render/Walks.cpp`: `walk_clips.fdg`
- `engine/sim/CameraRigComponents.h`: `world_cameras.fdg`
- `engine/sim/CameraViewportComponents.h`: `world_cameras.fdg`
- `engine/render/graph/TextureGraph.cpp`: `texture_run.fdg`
- `engine/render/ModelMerge.cpp`: `whole_merge.fdg`
- `engine/render/ModelMerge.h`: `whole_merge.fdg`
- `engine/render/StaticImpostorLod.h`: `whole_cards.fdg`
- `engine/render/TreeModel.cpp`: `whole_trees.fdg`
- `engine/render/TerraWeaveModelAdapter.h`: `whole_trees.fdg`
- `engine/render/TerraWeaveGrownTreeModel.h`: `whole_trees.fdg`
- `engine/render/ModelCards.cpp`: `whole_cards.fdg`, `whole_tree_cards.fdg`
- `engine/render/TerraWeaveArborBillboard.h`: `whole_tree_cards.fdg`
- `engine/render/TerraWeaveImpostorAtlas.h`: `whole_tree_cards.fdg`
- `engine/render/ImpostorMaskBounds.h`: `whole_cards.fdg`, `model_cards.fdg`
