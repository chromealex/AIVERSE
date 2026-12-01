# MACRO Stage 20C — user-authored surface graph

Parent: `95a308412d7432fecf39974628fc816bd76e546d`. Base feature branch at `523b2ff80c0e4956ebeaf4dab5d20bb676eec098`; own branch `feature/macro-surface-graph-20261201` (parallel fibre work preserved). 


### Stage 20C — user-authored MACRO Surface Graph

The existing Texture Graph typed DAG, editor, save/parameter/function/reuse, MCP catalog, validation and bake pipeline remain the only authoring owner. New bounded scalar nodes: macroGrains, macroFibres, macroCells, macroVeins, macroCracks, macroPores, macroFlakes, macroScratches. Each declares tileMetresU/V, featureMetresU/V (integral 1..256 repeats), relative width, jitter, density, uint32 seed, and chart axis u/v. Deterministic wrapped sites, at most nine candidate sites (three for directional rows), and resolution-based feature fade. These are artistic periodic morphology masks, not measured botanical models, exact cell SDFs or persistent primitives. Pores/cracks become recessed with negative amplitude. macroHeight maps a mask into signed physical metres encoded about R=.5; macroLayer adds signed layers and clamps to the shared bound. The existing normal node gains an explicit normalMetric=physical mode using tileMetresU/V and reliefBoundMetres for tangent gradients; legacy mode stays unchanged. Native CPU interpreter and existing Metal/Vulkan fused/materialized shader source paths consume the same validated definitions. All dimensions remain subject to the existing graph pixel-node limits.

Eight editable starter graphs: macro_leaf, macro_grass, macro_bark, macro_wood, macro_sand, macro_stone, macro_brushed_metal, macro_fabric. Existing texture graph catalog and templates expose these without a second editor. Compose arbitrary supported graph operations and functions, customScalar or formula nodes; no arbitrary native code injection or analytic Custom SDF intersection in this stage. Native surfaceGraphMetric/Profile checks that the physical normal reads exactly the exported height node, all ancestral morphology nodes share the metric chart and all signed layer nodes share the bound; maximum 512x512. The existing texture_graph_material_variant operation now accepts macroSurface=true and binds height.png, generated normalMap and a validated normalHeight MACRO profile through the normal material_set transaction. Studio's existing baked-set variant controls expose a Create MACRO surface material action. Texture importer metadata remains the existing owner; verify linear height/normal before use. The physical normal derivative uses the same quantized linear UNORM8 red samples as the exported height, including CPU, fused, two-pass and materialized shader sources. Red UNORM8 has no exactly zero signed midpoint (R=128 decodes to bound/255); this preserves the existing authored-height encoding rather than inventing a new format. Native parity is not verified.

Native glTF extras aiverseMacro.surfaceGraph can embed a valid self-contained graph instead of both authored normal/height images, with mode normalHeight and explicit matching tileMetres/maxDisplacementMetres. prepareMacroSurfaceGraph compiles and evaluates at asset preparation, retains only generated ordinary Model images and material bindings, at most 16 chart pairs/1 Mi texels per Model. No external graph image resolver or per-frame evaluation. Bad graphs, mismatched metrics, budget exhaustion or competing image bindings preserve the ordinary material. Only height and normal are consumed by this native embedded path; other graph outputs can be baked via the existing library route. Alpha Mask leaf/grass material retains existing optical/alpha/geometry owner and can use the generated normal map; analytical depth remains restricted by existing renderer admission (opaque eligible sources). This is a baked continuous relief authoring path, not arbitrary graph ray tracing, micrometre resolution beyond texture sampling, true fibre/vein solids, transparency-depth parity, or a new BRDF. The existing analytical grain/fibre route remains independent. No native build, CTest, GPU shader compilation, physical GPU, Studio typecheck/build, MCP runtime, catalog or visual acceptance executed. Authored CPU and source regressions for periodicity, distinct morphology, signed heights, metric consistency, template compilation, native Model import, and all three existing GPU source paths.

Example use: load macro_leaf in Texture Graph, modify physical scales and nodes, save the graph, Bake set, then Create MACRO surface material from an existing foliage base. Existing material library stores the new material and baked texture references; subsequent user edits require a new explicit bake/variant. No automatic overwrite or mutation of the base.

## Changed paths
- engine/render/graph/TextureGraphMacroSurface.h
- engine/render/graph/TextureGraph.h
- engine/render/graph/TextureGraphGpu.h
- engine/render/graph/TextureGraphTemplates.h
- engine/render/MacroSurfaceGraph.h
- engine/render/ModelGltf.cpp
- apps/editor/core/MaterialOps.cpp
- apps/studio-web/src/graphs/TextureGraphPanel.tsx
- tests/render/macro_material.cpp
- docs/features/macro-microgeometry.json
- docs/macro.md
- skills/visuals/aiverse-macro/SKILL.md
- docs/agents/graph-inventory.json
- docs/devlog/systems.json
- docs/handoffs/macro-stage20c-surface-graph-2026-12-01.md

## Verification and limitations

Only source changes and authored tests. No full checkout or native build, shader compile, CTest, Studio frontend/native build, MCP registry, catalog, physical GPU, or screenshot/quality evidence. No main merge. The separate TerraWeave/Luma integration remains on its own branch and has not been merged here. The visual grain/fibre solver is unchanged; this stage extends the actual existing procedural texture graph and produces sampled normal/height charts for its current renderer path. Graph-based analytic intersections, exact arbitrary UV/LOD/depth parity, more advanced custom SDFs, physically accurate veins/cells and thin-sheet analytical visibility are not delivered.

## Next

Review source and build focused macro_material/Texture Graph CPU and native GPU tests, actual Studio authoring/save/bake/reopen and rendered foliage/bark gallery, then extend selected graph primitive geometry to analytical rays beyond finite texture resolution. Sync parallel MACRO and TerraWeave/Luma branches only after compatible contracts and native evidence.

## Source review follow-up
Base implementation commit: `ef86de7f948d690823a566d0f1c06e32817f6ec3`. Correct native Json boolean type check, linear manifest validation, metric defaults/ranges precision, micrometre Studio input step, pore bowl morphology, temporary template lifetime and quantized height-gradient consistency. Added exact-byte slope regression. No new test execution, native compile or GPU acceptance.
