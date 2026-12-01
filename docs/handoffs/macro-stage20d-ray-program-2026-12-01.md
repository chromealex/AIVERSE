# MACRO Stage 20D — direct surface ray program

Parent: `268736ef3df207d7c18ebda1ac50780bbd32bc5c`. Branch: `feature/macro-surface-graph-20261201`. Preserves the prior Stage 20C user-authoring route and the parallel analytical grain/fibre work inherited from Stage 20B.


### Stage 20D — direct analytical Surface Graph ray program

The existing Texture Graph validator/parameter/function expansion remains the authoring owner. SurfaceRayProgram::compile lowers only the reachable pure scalar height closure, with one validated physical normal output and common metric tile/bound. The admitted operations are the eight macro morphology masks, constant, signed macroHeight/macroLayer, add/subtract/multiply/min/max/invert/remap/blend. At most 24 instructions and six morphology nodes. No arbitrary shader text, texture input/readback, discontinuous threshold or user SDF callback is admitted. Unsupported graphs remain on the existing baked path. A program is independent of the graph's authored bake resolution. The common morphology kernel now takes an explicit fade; texture baking preserves the previous resolution policy, while direct evaluation uses the physical projected footprint and a UV precision floor.

The CPU reference and generated MSL/GLSL functions evaluate the same scalar field continuously at any canonical chart UV. Each node also propagates a conservative local range bound: use the square-root edge modulus for ellipsoidal grains rather than an invalid global Lipschitz constant, bounded distance/row gradients for the other shapes, and clamped scalar arithmetic for composition. The ray query searches the positive displacement interval from farthest local displacement toward the source plane (nearest to the observer), with a 24-entry stack and 128 interval checks. It discards only intervals excluded by the propagated range plus numeric margin. An admitted root has a finite bracket width <= max(1e-12 m, 0.0005*authored bound); near-contact is reported separately from a bracketed root. An ambiguous interval or work/coordinate limit returns Indeterminate and no usable displacement, never a partial farther winner. Negative relief retains base coverage, rear/grazing rays retain the base. Finite-difference chart normals accompany successful contacts. This is a bounded positive height-field ray solver, not a proof of arbitrary SDF intersections, exact silhouette changes, exact floating-point interval arithmetic or micrometre world-depth precision.

MacroSurfaceRayGpu.h emits graph-specific functions from validated numeric parameters/opcodes, using the existing Metal/Vulkan Texture Graph source conventions. compileSurfaceRayCompute adds a diagnostic 1..256-query compute entry, two aligned 32-byte ray/result records (two vec4/float4 each), existing two storage bindings, no height texture/mesh/new persistent GPU owner. The CPU query and GPU functions have explicit Invalid/Miss/Hit/Indeterminate/NearContact statuses. The actual shared Metal/Vulkan texture-graph RHI acceptance fixture now authors a real dispatch/readback of seven procedural queries against CPU results; no execution is claimed. CPU regressions cover vertical grain hits, signed recess, footprint fade, periodic wrapping, resolution independence, unsupported operation refusal, each morphology range envelope, all eight starter graphs and shader source/ABI guards.

The new functions are NOT yet attached to ordinary Renderer3D/STRATA/MACRO replay, LumaWeave BVH, alpha-masked/transmitting receivers or Studio live ray preview. Existing baked material behavior remains the runtime fallback. Graph source-specialized shader caching, actual material/selected draw identity, depth and normal integration, and bounded per-view ray work must be implemented before activating this route. No new asset format, simulation state, persistent object, raw user code execution, or claimed arbitrary SDF support. Build, CTest, shader compilation, physical GPU, Studio and skill catalog NOT RUN.

## Native API

- Use the existing `texture_graph::compile(graph,overrides,resolver)`, then `macro::SurfaceRayProgram::compile(program,&error)`. Do not bypass the native authoring validator. Graphs outside the supported pure scalar subset stay baked.
- `program.field({u,v},radiusUv,footprintMetres)` is a local scalar interval oracle; the caller must supply finite chart inputs. `program.trace(SurfaceRayQuery)` validates a normalized metric chart ray and computes a bounded positive displacement/contact. Do not treat NearContact as an exact bracketed root; do not treat Indeterminate as clear visibility.
- `macro::compileSurfaceRayCompute(program,count)` produces MSL/GLSL source using the existing TextureResources compute layout (output slot 0, input slot 1). The caller owns compute/buffer lifetime and checked dispatch/fences. This is the diagnostic compute adapter, not production raster admission. Both aligned records are 32 bytes. No readback in a normal render path.
- `surfaceRayShaderFunctions(program)` supplies the shared source-specialized MSL-style function body; use the existing vector lowering for GLSL. It is not a cache key or a native pipeline receipt.

## Verification

Source-level review and authored CPU/GPU tests only. No local checkout, native compile, CTest, physical GPU execution, Studio build, shader compiler or catalog run. Suggested focused native targets: `aiverse_macro_material_tests`, `aiverse_texture_graph_metal_gpu_test` (or Vulkan counterpart on supported devices); existing CTest names `macro_material` and `texture_graph_metal_gpu` / `texture_graph_vulkan_gpu`. The real diagnostic fixture must report PASS MACRO procedural surface ray; a source compile or CPU oracle does not certify the physical GPU. No production activation, main merge or performance measurement.

## Changed paths
- engine/render/graph/TextureGraphMacroSurface.h
- engine/render/MacroSurfaceRayProgram.h
- engine/render/MacroSurfaceRayGpu.h
- tests/render/macro_material.cpp
- tests/render/texture_graph_gpu_acceptance.h
- docs/features/macro-microgeometry.json
- docs/macro.md
- skills/visuals/aiverse-macro/SKILL.md
- docs/devlog/systems.json
- docs/handoffs/macro-stage20d-ray-program-2026-12-01.md

## Next

Attach the validated analytical program to the existing material/selected draw owner with immutable provenance and a bounded pipeline cache; route actual MACRO2/3 raster depth and normals through the direct functions, explicitly fall back to the baked chart on unsupported or indeterminate rays. Add native matched HDR/D32 fixture and footprint/LOD transitions before applying the same source to thin surfaces and LumaWeave. User-defined SDF expression subsets need an independent bounded distance contract.
