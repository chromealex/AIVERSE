# MACRO Stage 20P4b — virtual BVH resolve

Parent: `5ab1d06b696491fe849d078a02862a82dc39ee84`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20P4b — guarded virtual-page GPU resolve

Additional runtime opt-in `AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE=1` (together with virtual capture, triangle replay, triangle resolve and existing paired-history flags) enables the 3..128-face page in PRISMA. One immutable RGBA32F sampled texture, full 32-row receiver mapping, 3216-byte UBO. Eight weak-certificate page slots; reuse exact shared ownership and replace only after a completed covering fence. Memory diagnostics count known page bytes. Two extra bounded virtual PSO entries; existing four nonvirtual entries retained. No additional pass, per-frame page mutation or readback. Unsupported texture/UBO, page packing, slot, PSO or admission failure vetoes the selected point row rather than approximating it.

Native traversal checks a global all-face positive incidence bound and finite conservative plane-position/edge-reserve domain before any BVH skip. The fixed 50-micrometre expanded bounds plus arithmetic slack are an engineering precision guard, not a rigorous floating-point proof. Every visited face retains the seam, normal and projection tests. At most 64 nodes and 16 candidate faces per raster ray, incomplete traversal always rejects. Same unique face at all nine rays in each frame, two independent graph roots, both actual D32 and displaced edge checks remain mandatory. At most 1024 candidate sites, 1179648 node checks and 294912 candidate-face checks in the worst case; these are encoded ceilings, not measured GPU timing. Native shaders and GPU tests NOT RUN; the existing CPU core is the only executed verification so far. STRATA exact selected-index proof bridge and unrestricted geometry remain open.

## API and ownership

- `PrismaMacroTriangleVirtualResolveShaders.h`: native integer page fetch, all-face guard, bounded complete traversal and pair predicate (added in preceding commit).
- `Prisma::macroVirtualTrianglePage`: weak proof cache, GPU-fence replacement, known memory accounting.
- `Prisma::macroPlanarReceiverProgram(...,virtualTriangle)` and virtual node/page statistics.

## Verification

Source anchors checked; new CPU/source tests authored, not run. Stage 20P4a standalone C++20 core PASS only. Full engine, native shaders, Metal/Vulkan, CTest, catalog and timing NOT RUN. Stage 20P4c authored the actual bent 8x8 grid fixture in the shared Metal/Vulkan test, including capture-only veto, positive history beyond face index 15, exhaustive CPU oracle for every changed pixel, native HDR/D32 parity, global caps, page reuse and cut rejection. CPU material fixture now builds a real 128-face metric chart. New assertions are NOT RUN. The STRATA exact selected-index bridge remains next. No main merge.

## Changed paths

- `engine/render/MacroSurfaceRayTriangleResolve.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/macro_material.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `engine/render/PrismaMacroTriangleVirtualResolveShaders.h`
- `docs/handoffs/macro-stage20p4b-virtual-bvh-resolve-2026-12-02.md`

## Stage 20P4c changed paths

- `tests/render/MacroRendererTestScene.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`

Standalone harness exact core blob `59ead4e55fd7e6ab3c81c6104749eeba93e0d246`, 512 layouts / 32768 queries / 528384 points PASS; no full engine/GPU acceptance.
