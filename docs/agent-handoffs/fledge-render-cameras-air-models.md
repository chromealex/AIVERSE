# fledge-render — cameras of a scene, air, skins of matter, moved vertices, scenes of still models

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-casters-grids-sky.md.

- New Fledge: `camera_order`, `camera_views`, `camera_blocks`; `air_sky`, `fog_regions`, `drawn_weather`, `seen_frame`; `body_shapes`, `mannequin`,
  `ground_tread`, `tread_roots`; `mesh_shapes`, `matter_skins`; `skin_covers`, `moved_vertices`; `texture_budget`, `picked_model`; `scene_groups`,
  `model_rows`.
- C++ that is left hands the numbers over: `engine/render/fledge/{CameraViews,MovedVertices,SceneGroups,ModelRows}.cpp` and
  `engine/render/{CameraSettings,PhysicalSkySettings,ProceduralMesh,GroundTread,SunShadowSkin,MatterSurfaces,ModelTextureBudget,ModelSurfacePicking,GiModelGeometry}.cpp`.
- Headers that only had calculations need a library now: what uses the cameras or the settings of the sky links `nemi_engine`, what uses models
  `nemi_models`.
- Of `GeometryScene.cpp` the STRATA parts and the calls of the renderer are left, and reading its JSON; of `Model.cpp` the uploads and the cache.
- Compiler: a generic function (`traffic.bend`) got the result type of a function with the same name in another file (`ground_tread.bend`), so the
  latter is `bent` now. To be reported to the Fledge repository with a small example.

Compared with the C++ before on GCC and Clang; digests, differences and speeds: docs/fledge/render.md.

Results (GCC, Linux): 57 tests of this area passed, among them the ten new ones. `animation_video_mocap_ops` failed because a helper program was not
built; `view_ground_tread`, `camera_client_adapter`, `camera_tour` and both `video_mocap_gpu` tests were not built and did not run.
Not run: `nemi_tests`, a full build, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: sprites and the tables and the scene of ray tracing.
