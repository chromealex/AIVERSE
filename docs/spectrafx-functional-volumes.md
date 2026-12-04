# SpectraFX Functional Volumes — in progress (2026-12-04)

Base: e171e29dcbd07ed2e21d6877d579ba1faf78cbf7. Own feature branch, no main integration.
Delivery record: docs/features/spectrafx-functional-volumes.json.

Goal: compact, genre-neutral time-addressable visual fields, with a shared transform and timed local field functions; no compulsory atlas or dense grid. Fire is the first example, not a special engine path. Existing gas solver remains independent and reusable for hybrid presentation; PHYSIS remains gameplay authority; PRISMA owns postprocessing.

Stages:
1. Bounded native field evaluator, common transform, timed parts, repeat/clamp, analytic shapes, detail tiers, CPU ray reference and first fire example.
2. Versioned asset codec/Graph v2 compiler; validated data and deterministic seeds; graph authoring and persistence; existing ECS SpectraSource integration.
3. Shared RHI GPU renderer (Metal/Vulkan/GLES), interval/tile culling, half/quarter resolution, depth-aware composite, temperature emission.
4. Studio/MCP edit, save/reopen, real captures, skill/catalog, Android A05s measurement and adaptive policy; no claimed frame-time until measured.
5. Optional hybrid flow, wind history, procedural detail stability and multiple effect presets.

Acceptance: bounded work/memory, time random-access, no atlas, compatible old graphs, validated bad input, CPU/GPU parity, native captures and physical Android profile. No ready or publishing status until required checks. Stage 1 is CPU reference only, not a replacement for a physically conservative fluid solver.

## Stage 2A — visual shape correction (2026-12-04; partial)

The first illustrative previews looked like glowing blobs and were not accepted
as realistic fire. Generic PartShape::TaperedColumn now provides an anchored
tapered centreline with travelling bend and world-time noise warp, compact
support and adjustable edge exponent. Optional thermal emission uses a warm
piecewise scene-linear temperature palette with axial cooling; this is an
approximation, not a spectral blackbody implementation. Legacy authored RGB
emission remains available. The fire example uses a persistent root, nine
asynchronous tapered tongues and a ground mask. No atlas, precomputed volume
frames or genre-specific renderer. CPU fixture source extended for shape,
cooling and invalid settings.

Next: coherent advected flame sheets and reaction-front erosion rather than
overlapping smooth supports; scattering/self-shadowing for smoke and dynamic
scene lighting; render the actual native field, compare video from two views
against real fire, and measure GPU on the A05s. Do not equate the source
changes with visual acceptance. No native build, CTest, GPU or visual
verification performed in this stage.

## Stage 2B — corrugated reaction-front supports

Sheet is a generic PartShape with finite thickness, taper, orientation,
advected multiscale coherent noise, edge attenuation and breakup. The
existing common time/envelope and global/local masks still apply. The
example uses nine individually oriented sheets. This is a procedural
approximation, not a solved combustion front. A standalone C++ preview
compiled the same sheet helper and ray-marched the flame-only approximate
preset at two angles; it omits full Field noise/mask processing and smoke.
The image is still too bright at the base, and is not accepted as realistic.
Next: improve thickness and breakup, add scattering/lighting and render
the complete native field. GPU/device, full CMake and CTest remain NOT RUN.

## Stage 2C — shared volume renderer integration direction

Analytic fields now include torn finite-width fronts and an optional bounded
CPU scattering reference. Desktop CTest fixture is registered. The existing
GpuVolumeRenderer and SpectraVolumeRenderShaders remain unchanged at this
stage. Next, extend their shared ray integration to accept a functional field
sampler as an alternative to the existing GpuGasGrid sampler. Reuse existing
depth clipping, HDR composition, RHI allocation lifetime, scene lighting,
quality and scene ownership; no second GPU volume renderer or gas solver.
Retain existing gas path and assets; validate both source types and hybrid
composition. CPU reference lighting is for validation, not a second production
lighting model. Exact-source build, CTest, native capture and A05s measurement
are not verified at this checkpoint.

## Stage 3A — shared GPU volume sampler (source, partial)

The existing volume::GpuVolumeRenderer now exposes drawFunctional with a
functional::Definition, absolute seconds, detail tier, normal PostFrame,
HDR scene/depth and existing Material/RenderSettings. compileGpuProgram
resolves active lifetimes, strength, size, transforms and mask motion once
per draw. It packs 128 bytes per active part, 48 bytes per mask plus a
32-byte program header; no 3D field allocation. The initial renderer
allocates immutable RHI storage snapshots per draw and retires their charge
on the submission fence. A production persistent upload ring and GPU
lifetime validation remain necessary. The renderer reuses the gas path's
HDR output target, depth reconstruction, bounded ray loop, lighting and
shadow integration; its second shader variant changes only field sampling
and authored RGB emission. Old gas source still uses the original grid.
Functional material detail and gas ember modulation are disabled to avoid
double application of authored detail. The current ray interval is a
conservative cube, not a tight per-part hierarchy. No hybrid mixing yet.

Metal and Vulkan source variants only, subject to existing capability
gate; GLES/Adreno mobile backend not added. No automatic ECS scene
admission, serialized graph or Studio controls yet. Fixture source covers
packing, activation, mask indices, detail filtering and shader source
selection. Exact-source compilation, shader compilation, GPU readback,
native visual acceptance and frame-time measurements NOT RUN. Next:
compile/validate both variants, exercise real GPU with old gas path as a
regression, add scene/graph source selection and adaptive GLES path.

## Stage 3B.1 — bounded persistent uploads and analytic sampling

The shared GpuVolumeRenderer lazily allocates up to three immutable-storage
slots per renderer. Each has fixed capacity 8992 bytes (32 header + 64 x
128 parts + 16 x 48 masks), so maximum resident logical slot allocation is
26976 bytes, excluding HDR target, RHI overhead and transient upload staging.
Slots use existing checked storage writes, GPU submission/completed fences
and the device allocation ledger; no blocking waits. On pressure or all slots
busy, return a failure rather than overwrite or silently change quality.
Counters expose successful uploads and busy rejections. Fence/retirement and
backend staging behavior need actual RHI testing.

GPU program packing now computes conservative oriented sheet bounds,
per-part horizontal bounds and a feature-scale hint. The common shader
clips camera and shadow rays against the tight world AABB rather than a cube,
culls individual parts before reading expensive parameters and uses the
feature-scale hint for the camera ray step count (still capped by settings).
This is not a BVH or a guarantee against aliasing of very thin structures;
all parts are still checked per sample. Gas path retains original cube
bounds and step policy. Masks, timed activation, existing renderer and
physical gas solver preserved.

Local independent Python check of rotated envelope math: 100000 random cases
passed; not native engine test. Added CPU fixture source assertions for
actual sheet support containment at each detail tier. Exact-source native
build, CTest, shader compilation, GPU readback, image quality and A05s FPS
NOT RUN. Next: GPU verification, hybrid sampling and scene/graph authoring,
then mobile GLES backend and measured quality policy. No main merge.
