# Agent rules: Renderer3D modules

`Renderer3D` keeps the public API, the draw queues of the current scene and the order of passes
(`Renderer3D::render()` in `Renderer3D.cpp`). Every other piece of state belongs to one module: a class with its own
header `engine/render/Renderer3D<Name>.h`. The renderer holds each module by value.

| Module | Header | Owns |
|---|---|---|
| `SunShadowMapPass` | `Renderer3DSunShadow.h` | sun shadow map, far cascade, fitting |
| `VirtualShadowPass` | `Renderer3DVirtualShadows.h` | sun and local virtual shadow pages, their receivers and statistics |
| `NereidWaterPass` | `Renderer3DWater.h` | water programs, ripple atlas and scheduler, reflection plane |
| `SceneCapturePass` | `Renderer3DTrace.h` | scene colour/depth copy, screen-space reflections, traced sun |
| `RayTracingPass` | `Renderer3DRayTracing.h` | ray tracing scene, material tables, reflections |
| `PlanarMirrorPass`, `ReflectionProbePass` | `Renderer3DMirror.h`, `Renderer3DProbes.h` | mirrors, probe atlas and bakes |
| `ObjectMotionPass` | `Renderer3DMotion.h` | motion vectors, per-view history, reactive mask |
| `SurfaceOutputPass`, `OpaqueAoGeometry` | `Renderer3DSurfaces.h`, `Renderer3DAoGeometry.h` | surface buffers, AO replay and AO geometry |
| `SelectionOutlinePass`, `SkyDomePass` | `Renderer3DSelection.h`, `Renderer3DSkyDome.h` | outline mask, sky dome |
| `MacroSurfacePass` | `Renderer3DMacro.h` | MACRO detail, surface rays, tiles, receivers |
| `ModelPipelineCache`, `ModelMaterialGroups`, `ModelLodSettings` | `Renderer3DPipelines.h`, `Renderer3DMaterialGroups.h`, `Renderer3DModelLod.h` | model shaders and pipelines, material identity, LOD policy |
| `CpuModelBatches`, `GpuModelDraws`, `StaticModelCaches`, `PersistentSceneStaging` | `Renderer3DCpuBatches.h`, `Renderer3DGpuDraws.h`, `Renderer3DStaticModels.h`, `Renderer3DPersistentScene.h` | CPU multi-draw, GPU-authored draws and Hi-Z, static packets, persistent scene |
| `CustomDrawQueue` | `Renderer3DCustomDraws.h` | custom draw callbacks and receiver evidence |
| `VirtualTextureFeedback`, `BakedLightingBinding` | `Renderer3DFeedback.h`, `Renderer3DBaked.h` | virtual texture feedback, baked lighting |
| `ModelSubmissionLog`, `StrataIcbProbePass` | `Renderer3DSubmissionLog.h`, `Renderer3DStrataProbe.h` | submission diagnostics, STRATA ICB probe |

Value types that callers use without the renderer: `MeshBuilder.h`, `RenderSettings.h`, `PostProcess.h`,
`ModelDraw.h`, `ModelRenderStats.h`. `Renderer3D.h` includes them, so existing includes keep working.

## Rules

- New renderer state goes into the module that uses it, as a private field. Add a field to `Renderer3D` only when
  several modules read it for the whole frame (camera, target size, device, queues).
- A module reads another module through a public getter or a named operation (`macro_.countRefusal(...)`), never
  through its fields. `Renderer3D` is a friend because it schedules the modules and forwards the public API.
- A method takes `Renderer3D&` only when it needs the frame or another module.
- Modules that start, drop or release state implement `beginScene`, `clearScene`/`discardScene` and `shutdown`. Extend these
  instead of adding assignments to `Renderer3D::beginScene()` or `Renderer3D::shutdown()`.
- `shutdown` runs after the device is idle; its place in `Renderer3D::shutdown()` is part of the contract.
- A new `.cpp` goes into both renderer source lists in `CMakeLists.txt` (the runtime and `aiverse_tests`).
- A refactoring must keep Metal frames byte-identical: `tests/render/renderer3d_split_parity.sh BASE BUILD_DIR`.
- Whole scenes, any desktop OS: `tools/renderbench/renderer_parity.py` captures the museum scene, its variants and five demos from two builds and compares them.
