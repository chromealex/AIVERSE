# SpectraFX Functional Volumes — in progress (2026-12-04)

Base: e171e29dcbd07ed2e21d6877d579ba1faf78cbf7. Own feature branch, no main integration.
Delivery record: docs/features/spectrafx-functional-volumes.json.

Since 2026-12-29 the calculations are Fledge, one code for the shaders and the processor: `engine/compute/shaders/flames.fdg` (shapes, wind,
optics), `flame_rays.fdg` (where a ray gets its steps), and in `engine/fledge/`: `flame_rows.fdg` (packing), `flame_field.fdg` (samples, light, rays),
`flame_batch.fdg` (cells, several effects, tiles), `ray_plans.fdg`, `flame_quality.fdg` (size on the screen, GPU time), `flame_scene.fdg` (which effects are
drawn). C++ keeps `SpectraFunctionalVolume.h`, `SpectraFunctionalQuality.h`, `SpectraFunctionalBatch.h` and `SpectraFunctionalAssetTypes.h`. The stages below
name the headers of their time. `sampleContinuous`, `sampleFiltered` and `marchPlanned` are `Field::sample` and `Field::march` now, `planRayBins` is
`planRay` with `exact` false, `BatchField` is `sampleBatch` and `marchBatch` over a packet.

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

## Stage 3B.2 — hybrid field sampling (source, partial)

Existing GpuVolumeRenderer::drawHybrid takes a published GpuGasGrid and
a functional Definition. It borrows the grid's normal RHI view, preserves
its physical solver, and binds the compact functional program alongside
the grid. Metal/Vulkan variants use the common depth, lighting, shadow
and ray integration body. Density and RGB emission are mixed before the
single transmittance integration, not as two composited volumes. Separate
gains for gas density/emission and analytic density/emission avoid mandatory
double contribution. Heat coupling is configurable, as is a bounded visual
velocity backtrace (default .07 seconds, max .16 world units). This is
presentation-only deformation, not persistent advection or solver feedback.
Global and local analytic masks remain at original unwarped sample coordinates.
The ray AABB covers the union of the gas bounds and padded functional bounds.
The old gas and pure functional paths remain available. Hybrid currently
disables legacy gas smoke-detail/ember modulation to avoid applying it to
both sources; existing separate gas mode is unchanged.

Hybrid header is seven float4s (112 bytes) versus two for pure functional.
Three reusable slots now reserve at most 27,216 logical bytes per renderer
(9,072 each), excluding existing gas buffers, HDR texture and RHI overhead.
Vulkan TextureResources ABI uses buffers 12..15, Metal slots 0..3.
The program uses existing checked writes and fence protection.

Eight source-level consistency checks verified matching bindings, header
offsets, anchored masks, bounds padding and setting ranges; no shader compiler.
An independent Python 48^3 semi-Lagrangian gas preview (93 ticks, approximate
pressure) and C++ ray integration using the existing sheet/lighting helpers
rendered 13 frames and two angles, with a second 13-frame run including
bounded gas-velocity deformation. The preview does not execute the full
engine field/solver or GPU shaders and uses artistic density/exposure settings.
Images delivered in chat only; not native validation, not accepted realism.

Exact-source build, CTest, GPU shader compilation and execution, scene/graph,
Studio and Android GLES/A05s performance NOT RUN. Next: verify current
native gas/functional/hybrid paths and buffer retirement, improve sampling
and flame contrast, asset/graph and scene integration, mobile path.

## Stage 3C — local optical contrast and compact billows (partial)

Optional Part::reactionContrast modulates thermal emission by the local
front support rather than only axial cooling. Zero preserves the existing
height-only profile. The GPU part's formerly reserved flags.w carries
the new value; the 128-byte part stride and buffer capacities do not change.
Ellipsoid warp now optionally erodes the interior using advected multiscale
coherent noise; it stays inside the original ellipsoid, preserving the
conservative packed bounds. Warp zero and detail tier zero retain the
unmodified ellipsoid. This is a procedural visual model, not a reaction
kinetics solver. CPU and shared Metal/GLSL sampler formulas updated.
The authored fire has varied heights/root positions, hot thin fronts and
carved smoke. Existing gas solver remains unchanged.

Reproducible CPU preview source: examples/spectrafx/flame_pictures.fdg, on all
cores. FLEDGE is the compiler; from repo root build the program `flames`:
`python3 tools/fledge/run.py --release flames examples/spectrafx/flame_pictures.fdg`
`./flames picture 2.1 0.3 front.ppm 256`
and `./flames picture 2.1 1.65 side.ppm 256`.
Its other commands: batch, tiles, cells, scene (pictures), export, document
(documents of a field), steps, convergence, noise, grid, timing (numbers).
Arguments: seconds, yaw radians, PPM path, image width. Uses Field::march,
192 steps, optical extinction 3.8, ambient and one point light, and simple
display mapping. Not the native HDR GPU pipeline and not a hybrid gas capture.

Local verification: exact Git blob hashes checked for Field, sheet,
lighting, optics, preset and preview source. Built with
g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror using minimal local
copies of the necessary Math3D and SpectraVolumeGrid helper definitions,
because the full repository checkout is not available in the execution
environment. A separate local assertion executable passed 62,500
billow positions/tiers plus temperature contrast, valid preset, atomic
invalid edit and anchored ground-mask checks. Two 256x320 stills and
12 144x180 animation frames rendered. Images shared in chat, not committed.
Native CMake/CTest, MSL/GLSL compilation, actual GPU, hybrid visual
parity and A05s performance NOT RUN. The base is still overly uniform
and bright; realism remains unaccepted. Next: remove synchronous
root appearance and improve smoke structure; verify native shaders and
integrate assets/scene/editor, then measure mobile.

## Stage 3D — independent roots and signed twisting sheets (partial)

SheetShape::twist is a signed height-dependent local rotation in [-2.5,2.5]
radians, with smooth absolute-time modulation. Zero retains the old sheet
orientation. The shared GPU sampler uses the existing motion.y lane for
sheet twist (other shapes retain bend); the part remains 128 bytes.
Twisted sheets use a conservative horizontal circumscribed disk bound
over all angles, while untwisted sheets retain tighter oriented bounds.
The existing gas solver, common renderer, time model and mask semantics
are unchanged. No fluid vorticity feedback is introduced.

The example now authors 4 independent roots, 12 sheets with varied signed
twist, timing, height and strength, and 12 overlapping carved smoke
functions, plus the ground mask. The lower root and sheet supports are
staggered to reduce the uniform luminous base. This does not yet solve
the overly smooth plume or bright base.

Local CPU probe compiled the exact sheet, preset, Field and preview source
(blobs matched) against the same minimal dependency subset as Stage 3C:
g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror for preview;
-O2 -Wall -Wextra -Werror for the support test. 393260 signed-twist
support samples, 21495 occupied, across 5 twists and 4 tiers, with
finite/bounded support, invalid twist/atomic compile, preset and ground
mask assertions passed. The native fixture also checks the packed twist
lane and packed conservative bounds; that fixture has not been run.
Two 256x320 stills and 8 128x160 animation frames rendered with actual
Field::march, fixed previous camera/exposure. Images in chat, not a
native GPU capture or acceptance evidence. Full build, CTest, MSL/GLSL
compilation, Metal/Vulkan, Studio, GLES and A05s measurement NOT RUN.

Next: improve reaction-front structure and billow contrast, address the
remaining bright base with localized emission/opacity, validate native
shader variants and integrate the shared asset/graph/scene paths.

## Stage 3E — local angular vortices and variable sheet thickness (partial)

Sheet warp now optionally adds a radius-, height- and time-dependent angular
perturbation, plus advected local thickness reduction. Tier zero and warp
zero retain the previous sheet support. Angular deformation preserves radial
extent; thinning never expands the original band. Packed sheet bounds use a
circumscribed disk whenever rotation can vary; the sampling hint includes
the maximum thinning from breakup and warp. The existing shape-specific
motion.z lane carries warp; no additional GPU part bytes, simulation
history, textures or renderer. CPU and shared GPU sampler source changed.
This is visual deformation, not a physical vorticity solver.

The preset enables independent vortex intensities, reduces root and sheet
thermal gain, increases smoke density and softens its support exponent.
Standalone CPU build used exact branch Field, sheet, preset and preview
blobs (hashes checked) with minimal math/volume-helper dependency subset.
g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror for preview;
-O2 -Wall -Wextra -Werror for support assertions. 1179780 samples across
five twists, three warp strengths and four tiers, 57561 occupied; finite
support, conservative disk bounds, preset, validation and ground mask
passed. Two 160x200 stills at t=2.1, yaw .3 and 1.65, plus six 96x120
frames t=1.8+i*.12. Same previous preview camera/exposure. Image output
uses actual CPU Field::march, not GPU or hybrid grid. Bright base and
smooth smoke remain. Full CMake/CTest, native shader compilation, GPU,
Studio, GLES and A05s measurement NOT RUN. The native fixture source was
updated, not executed. No visual acceptance or main merge.

Next: coherent connected turbulent plume, localized emissive contrast,
thin-front sampling convergence, native GPU validation, asset/graph/scene
integration and mobile performance measurement.

## Stage 3F — connected analytic plumes and thermal root fade (partial)

Generic PartShape::Plume provides a continuous expanding column with a bounded
advected centreline, nonzero density backbone and multiscale erosion. Existing
taper, bend, warp and rise parameters are reused; the bound is 1+bend in
normalized horizontal coordinates. Optional rootFade attenuates only thermal
emission near the local root; authored RGB emission, density, temperature and
masks are unchanged. Default zero preserves the old optical behaviour.
The GPU sampler uses optical.y (previously unused in rendering) for rootFade;
CPU Part::temperature remains intact. Part stride remains 128 bytes.
The new preset has 4 compact roots, 12 sheets, 2 hot plumes and 2 smoke
plumes, one ground mask. No new texture, grid, history or separate renderer.
The existing gas simulation and hybrid source path are preserved.

Local exact branch blobs verified for optics, Field, sheet, lighting, preset
and preview. Compiled with g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror
against the previous minimal math/volume-helper subset; independent probe
built -O2 -Wall -Wextra -Werror. 3000564 samples across 3 bends, 3 warp strengths
and 4 tiers; 130140 occupied. Finite support, bounds, thermal root attenuation
without changes in density or temperature, invalid edit atomicity, preset and
ground mask PASS. Native C++ fixture expanded but not run. Two 160x200 stills,
eight 112x140 frames at t=1.7+i*.105, yaw .3, side yaw 1.65; actual CPU
Field::march, fixed prior camera/exposure. Not native GPU or hybrid grid output.
Visual quality remains stylized; smoke shading and reaction-front coherence
still need improvement. Full native CMake/CTest, MSL/GLSL compile, GPU
execution, Studio, GLES and A05s measurement NOT RUN. No merge or publication.

## Stage 3G — rolling plume density and scattering fill (partial)

Plume supports signed roll via SheetShape::twist. It rotates the internal
advected noise domain and perturbs axial phase with radius, modulating large
density lobes without expanding the support. Zero roll, zero warp and detail
zero retain the previous plume function. The GPU packs plume roll in sheet0.x
while sheets retain yaw; 128-byte part stride and existing bounds unchanged.
CPU directional light and optional scatterFill now approximate extra volume
lighting by remapping transmittance between T and T^(1/4). The existing GPU
renderer uses RenderSettings::scatterFill in camera.w for sun/point volume
lighting only; no receiver shadow remap, no uniform size change. Default
zero preserves the single-scattering formula. This is an artistic bounded
approximation, not a physical multiple-scattering solution or solved vortices.
No new physical solver, texture, history or separate renderer.

Preview argument 5 selects optional side-lit lighting (1), default 0 keeps
previous settings: ./flames picture 2.1 .3 front.ppm 160 1.
Camera/exposure unchanged. Opposite signed smoke rolls and density adjustment
in the 20-part preset. Local exact changed blob hashes verified; preview
compiled g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror with minimal
math/volume-helper subset. Independent -O2 probe: 15002820 samples across
five rolls, three bends, three warps and four tiers, 649320 occupied,
259368 changed; finite/bounded support, zero-control parity, light fill
bounds, directional attenuation, preset and ground mask passed. Three
160x200 stills (old and new lighting at yaw .3 and new at yaw 1.65) and six
96x120 frames from actual Field::march. Smoke still appears soft, flame
stylized. No native GPU capture. No MSL or GLSL compiler present in this
environment; full engine build, CTest, shader compilation, GPU, Studio,
GLES and A05s measurement NOT RUN. Native fixture source updated only.

## Stage 3H — animated plume silhouette (partial)

Part::plumeEdge (0..1, default 0) deforms the actual outer radius with advected
angular noise at up to three scales. Unit-circle coordinates avoid an atan2
seam; a smooth radial fade preserves the centerline. The width multiplier
is bounded in [0.35,1.65], and CPU and packed GPU horizontal bounds include
0.65*edge in normalized units when detail > 0. Tier zero and edge zero
retain the previous plume formula. The GPU uses shape-specific sheet0.z
(no change to 128-byte part stride); signed roll remains sheet0.x. Masks
and common gas/functional/hybrid renderer remain unchanged.
The preset enables edge=.95 on its two smoke plumes and adjusts edge power
from 1.25 to .85. This is bounded visual turbulence, not physical fluid
vorticity. GPU source updated but not compiled or executed.

Local changed CPU blobs verified against branch. Standalone preview
compiled g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror using existing
minimal math/volume-helper subset. Independent -O2 probe: 4252500 samples
across three edge values, three bends, three signed rolls and four detail
tiers; 78194 changed, 7861 newly occupied outside previous support.
Finite bounded support, zero-control parity, invalid edit, preset and
ground mask passed. Two 128x160 stills (yaw .3/1.65, t=2.1) and six
96x120 frames (t=1.8+i*.12) produced via Field::march with previous side-lit
preset. The silhouette changes, but smoke and flames still look stylized.
Native fixture source updated, not run; full engine build, CTest,
MSL/GLSL compile, GPU, Studio, GLES and A05s NOT RUN.

## Stage 3I — shared effect-local transport and cooling transition (partial)

Definition::transport adds optional common horizontal displacement and a
height/noise-dependent hot fraction, shared by all analytic parts. Original
world/effect-local positions still control masks. Hot thermal parts lose
emission and acquire additional scalar density as the hot fraction declines;
nonemissive parts are attenuated in the hot zone. Explicit RGB emission
is unchanged. This is a visual cooling/soot-density proxy, not conserved
reaction chemistry, soot spectral absorption or persistent fluid transport.
Default amplitude and coupling are zero; tier zero disables spatial warp.
The existing hybrid gas velocity backtrace still applies ahead of the common
analytic warp. The gas solver is unchanged.

GPU program adds three float4 header rows (48 bytes per effect); pure
header 5 rows, hybrid 10 rows. Existing 128-byte part stride remains.
Conservative horizontal bounds include amplitude*effectScale. Existing
hybrid gas header indices unchanged. Same shared HDR renderer and slots.
Three slots now reserve at most 27360 logical bytes (9120 each), excluding
gas, HDR target and RHI overhead. CPU/GPU formulas mirror each other in
source; shader compilation and GPU parity are not verified.

Local preview and assertion probe compiled with g++ -std=c++17
-O3 -fopenmp / -O2, -Wall -Wextra -Werror, using the previous minimal
math/volume-helper subset. Git blob hashes verified for Transport, Field
and preset. Probe: 1968624 transport samples, bounded displacement,
zero controls, thermal attenuation and increased density, 100 anchored
mask checks, invalid edit and preset passed. Two 128x160 stills and six
96x120 frames from actual Field::march with previous side-lit settings.
Native fixture source updated but not executed. Full CMake/CTest,
MSL/GLSL compile, GPU, Studio, GLES and A05s NOT RUN. Visual result still
soft/stylized. Next: native shader validation, true soot absorption vs
scattering, coherent flame structure and sampling convergence, existing
graph/scene integration and mobile budget. No main merge or publish.

## Stage 3J — independent scattering and soot absorption (partial)

Transport::sootAbsorption (0..1, default 0) converts a configurable fraction
of nonemissive density and generated soot density from scattering-eligible
to absorption-only. Total density, thermal emission, temperature and
Beer-Lambert transmittance remain unchanged. CPU Sample::scatteringDensity
and GPU MediumField::scatter carry the scattering-eligible component;
the common HDR marcher weights its scattering contribution by the ratio
of eligible density to total density. The gas path retains its existing
scattering treatment; hybrid weights both sources before one integral.
Shadow rays continue to use total density. This is a grey optical model
with artistic classification of nonemissive parts as soot when enabled,
not wavelength-dependent absorption or measured soot chemistry. The
existing material scattering color/albedo still applies. Default zero
reproduces previous optical treatment. Reserved transportReaction.w carries
the new value; no extra header or part bytes. Existing masks and bounds
unchanged. Fire preset uses .72; preview optional argument 6 overrides it.

Local exact hashes verified for Transport, Field, fire preset and preview.
Standalone preview built g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror
against the previous minimal math/volume-helper subset. Separate -O2 probe:
93636 samples at three times and four detail tiers, 13696 affected; total
density, temperature and emission unchanged; pure absorber zero scattered
radiance with same nonzero opacity; legacy zero and invalid setting PASS.
Two 96x120 A/B stills at t=2.1, yaw .3, side-lit mode, and another view at
yaw 1.65; six 80x100 animation frames. Actual CPU Field::march, not native
GPU or hybrid capture. Smoke darker but image remains stylized. Full native
build/CTest, MSL/GLSL compile, GPU, Studio, GLES and A05s NOT RUN.

## Stage 3K — bounded bifurcating reaction sheets (partial)

Generic PartShape::BranchSheet extends the existing finite-thickness sheet
support. A single time-dependent vertical stretch (0.83..1) is shared by
both branches; normalized lateral displacement increases above h=.28 and
is bounded by .48. Above the fork the two shifted sheets share seed,
folds and timing. Their union takes max rather than summing overlapping
support. Optional neck visibility attenuation modulates the secondary
branch. Tier zero evaluates only the primary; existing other shapes
unchanged. This is a procedural bifurcation, not a graph of physically
connected surfaces, a topology solver or persistent fragment simulation.
The CPU and shared Metal/GLSL source use corresponding formulas; no
new GPU record fields or extra renderer. Packing uses existing sheet lanes
and conservative circumscribed disk + .48 horizontal bound. Preset remains
20 parts, of which eight are branching sheets. Heights and gains also
changed, so the visual comparison is not an isolated branching A/B.

Local exact Git hashes matched for Sheet, Field and fire preset.
Standalone C++ preview g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror
against the existing minimal dependency subset. Independent -O2 probe:
6787368 samples over three yaws, three twists, two warp values and four
tiers; 59114 occupied, 36529 tier-dependent above fork height. Finite
bounded support, stem equivalence with same stretch, valid 20-part preset,
ground mask and atomic invalid edit PASS. Native fixture adds packed shape,
twist and bounds assertions; not executed. Prior and new 128x160 stills
at t=2.1/yaw .3, side yaw 1.65, eight 96x120 frames t=1.7+i*.1.
Actual Field::march with same side lighting and exposure. Flame remains
ribbon-like. Native shader compilation, full CMake/CTest, GPU execution,
camera-driven microdetail, Studio, GLES and A05s NOT RUN or not implemented.
No main merge or publication. Next: verify native shader variants and
sampling convergence; improve connected turbulent reaction surfaces
and camera-adaptive detail, asset/graph/scene integration and mobile budget.

## Stage 3L — turbulent scalar iso-fronts (partial)

Generic PartShape::IsoFront evaluates a finite-width band around a time-varying
3D scalar isosurface. The scalar combines tapered radial support with
advected multiscale noise; bounded centreline displacement, local thickness,
axial fades and breakup govern the emissive front. This is not a mesh,
an exact signed distance field or a reaction chemistry solver. All
supports are bounded by 1+bend horizontally and 1 vertically. The packed
128-byte GPU record reuses existing shape lanes; the thin-feature estimate
is heuristic, not a distance bound. The common GPU sampler source mirrors
the CPU implementation; existing shapes remain available.

examples::fireIso replaces twelve sheet/branch functions with five IsoFront
functions; 13 active authored parts instead of 20, including unchanged
roots, hot plumes and smoke. Legacy fire() remains as regression reference.
The preview defaults to fireIso; optional seventh argument 0 selects old
preset: ./flames picture 2.1 .3 frame.ppm 128 1 .72 0.
The new preset is not an isolated shape-only A/B; heights, gains and
positions were authored for the alternative.

Four changed C++ blob hashes matched GitHub after final tuning. Standalone
preview compiled g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror with
existing minimal math/volume-helper subset. Independent -O2 probe:
9001692 support samples over 3 bends, 3 warp values, 4 tiers, 3 times;
92891 occupied, 92769 changed from zero warp; 86700 full Field samples;
finite bounded support, density/scatter bounds, ground mask, preset
and atomic invalid edit PASS. Three 128x160 stills (legacy/new yaw .3,
new yaw 1.65) and six 96x120 frames at t=1.7+i*.12 from Field::march.
The new flame remains too smooth; no visual acceptance. Native fixture
updated, not executed. Full CMake/CTest, MSL/GLSL compile, GPU, Studio,
camera-adaptive microdetail, GLES and A05s measurement not run/implemented.
Next: native verification and sampling convergence, more irregular
reaction geometry, camera-adaptive detail and mobile integration.

## Stage 3M — optional 3D reaction network and convergence diagnostic (partial)

Part::isoNetwork (0..1, default 0) blends an additional advected scalar
ridge field with IsoFront and adds cavity erosion. Tier zero and network
zero preserve the prior formula. It remains a compact visual field, not
a physical chemistry or topological connectivity solver. GPU sheet0.x
is shape-specific for IsoFront, no change to 128-byte part stride.
The alternative fireNetwork() preset modifies only isoNetwork (.65)
on the five IsoFront parts; 13 parts total. fireIso() remains the A/B
reference. Preview argument 7 selects 0=sheet, 1=iso, 2=network (default),
argument 8 selects 1..256 midpoint steps.
Example: ./flames picture 2.1 .3 frame.ppm 96 1 .72 2 192.

Local exact hashes for optics, Field, fire preset and preview matched
GitHub. Standalone C++ build with the previous minimal math/volume-helper
subset, g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror.
Independent -O2 probe: 2322432 samples, 28625 occupied, 30672 changed;
finite conservative support, tier-zero parity, valid 13-part preset,
ground mask and atomic invalid edit PASS. Native fixture source updated,
not executed. Two 96x120 A/B stills, six 80x100 animation frames generated
with actual Field::march and identical camera/exposure/lighting.

New `flames convergence` (examples/spectrafx/flame_pictures.fdg)
reports emission/absorption-only CPU midpoint convergence for 3840 rays
on a 32x40 grid at 3 times (1.8,2.1,2.4), axis-aligned view, tier 3,
extinction 3.8, reference 256 steps. Relative L1 errors in integrated RGB
sum, relative L1 alpha and missed bright rays (reference RGB sum > .02,
candidate < .001):
32: .436337 / .021932 / 20
64: .260661 / .008746 / 5
128: .132354 / .003294 / 1
192: .072920 / .001603 / 0.
Reference is not ground truth and excludes lighting. These are CPU
quadrature errors, not GPU quality or FPS. Visual result remains stylized.
Full native build/CTest, MSL/GLSL compile, GPU, Studio, GLES/A05s NOT RUN.
Camera-adaptive detail and better integration remain pending. Next:
test higher-resolution reference and per-ray occupied-interval sampling,
avoid blindly reducing steps on mobile; validate GPU shader variants.

## Stage 3N — occupied-interval CPU ray integration (partial)

SpectraFunctionalRayPlan.h consumes a compiled GpuProgram, intersects each
active optical part's conservative box with the ray, adds the shared
transport displacement, and sweeps sorted endpoints. It merges overlapping
intervals without double-counting distance and reserves one primary sample
per occupied segment; remaining samples are apportioned by weighted length.
Hot intervals receive an optional 1..16 weight. Too many intervals fall
back to one covering interval rather than dropping support. Empty rays
need zero primary samples. marchPlanned reuses Field::march and composites
segments front-to-back. The caller must pair the compiled program, Field,
time, tier and ray; arbitrary mutable or mismatched plans are not certified.
The planner does not bound quadrature error; masks remain in Field. No
camera-adaptive LOD, GPU dispatch changes or extra GPU storage in this stage.

Standalone CPU comparison (`flames steps`) used 3840 rays,
three times, axis-aligned view, tier 3, extinction 3.8, no lighting, and
1024 midpoint samples in four 256-step intervals as reference (not exact
ground truth). 245 rays had no candidate box; conservative occupied length
fraction .909412. Relative L1 RGB-sum error fixed / weighted (4):
32 .427144/.364481; 64 .255168/.186548; 128 .112515/.076503;
256 .039246/.020296. Missed bright rays fixed/weighted: 21/15, 6/3,
2/0, 0/0. Budget applies to primary samples, not shadow samples or
planner cost. 64 weighted does not match 256 fixed quality.
18 standalone planner contract assertions PASS, including overlap, gaps,
fallback, depth clipping, transport padding and invalid plan rejection.
Native fixture now calls same helper, but full fixture not run.
Exact local planner/GPU data/Field/benchmark/preview blobs matched branch;
standalone compiled with minimal math/volume-helper subset, g++ -std=c++17
-O3 -Wall -Wextra -Werror (preview -fopenmp). Four 128x160 stills and
six 96x120 frames via CPU marcher with side lighting. Preview arg 9:
0=uniform, 1..16=weighted, e.g.
./flames picture 2.1 .3 frame.ppm 128 1 .72 2 64 4.
Full CMake/CTest, shaders, native GPU, GLES/A05s and performance NOT RUN.
Next: tighter hot support intervals, inexpensive GPU-friendly bounded
planner rather than per-pixel full CPU sort, shader/device verification
and measured mobile quality. No main merge or visual acceptance.

## Stage 3O — bounded fixed-bin GPU scheduler (partial)

Opt-in RenderSettings::adaptiveHotWeight (0 legacy, 1..8 adaptive) selects
the fixed-bin scheduler in the common functional/hybrid compute shader.
It projects conservative active-part boxes onto 16 ray bins, maintains
occupied and hot masks, scans equal-weight runs and allocates one sample
per run plus integer proportional remainder. No per-pixel sort, new
GPU buffer, texture or uniform bytes. Existing primary sample cap wins;
fallback to uniform integration when runs exceed budget. Shared
transport padding and hybrid gas/backtrace bounds are included. Gas-only
renderer does not select adaptive scheduling. Shadow sampling unchanged.
GPU source is not compiled or executed. CPU mirror covers pure functional
volumes; hybrid and jittered GPU rendering are not validated by it.
No camera-adaptive LOD yet.

Exact local new planner, benchmark and preview Git blobs matched.
Standalone g++ C++17 -O3 -Wall -Wextra -Werror, minimal math/volume-helper
subset (preview -fopenmp). Isolated contract header: 11425 checks over
2772 ray plans, conservative coverage vs exact sweep, ordered positive
segments, budget, fallback and transport padding PASS.
3840 rays with same three times and 1024-step reference as Stage 3N:
relative RGB-sum L1 fixed/clipped vs bins4:
32 .427144/.294340; 64 .255168/.156661; 128 .112515/.066580;
256 .039246/.015653. Fixed and global-clipped baseline coincide in this
particular ray sample. Missed bright rays fixed/bins4: 21/12, 6/2, 2/0, 0/0.
Occupied fraction .689437, 245 empty rays. CPU quadrature comparison excludes
lighting, planner cost, GPU jitter and shadow samples; no FPS inference.
Three 96x120 stills, six 80x100 frames actual CPU Field::march with
fixed-bin plan. Preview final argument 1 selects bins:
./flames picture 2.1 .3 frame.ppm 96 1 .72 2 64 4 1.
Full engine/CTest, MSL/GLSL compile, native GPU, GLES/A05s NOT RUN.
Next: native shader acceptance, fixed-bin GPU parity and timing, then
screen-space detail selection; 64-step parity with 256 not achieved.

## Stage 3P — camera-local screen-space quality (partial)

SpectraFunctionalScreenQuality.h projects all eight corners of the conservative
active AABB using the existing PostFrame view projection, including the
camera-relative path. Uncertain/eye-plane projections keep maximum permitted
quality, not visibility culling. Optional ScreenQualityPolicy chooses a
discrete tier from projected extent thresholds (32,96,240 pixels), with
15% caller-owned per-effect/per-view hysteresis. Smoothstep interpolates
primary and shadow sample caps, rounded to integers. Defaults disabled;
ScreenQualityPolicy::mobile() is an explicit preset (16..64 primary, <=2
shadow), not measured hardware auto-selection. Caller limits always win.
Existing Functional/Hybrid draw compiles the chosen tier, projects the
conservative union including gas/backtrace for hybrid, and applies caps.
Gas-only draw remains unchanged. No new GPU storage or uniform layout.
The optional state pointer belongs to the caller; use distinct state for
each effect/view and reset after camera cuts if desired. State changes on
successful submission or successful empty result. No fractional octave or
part blending: tier switching can still pop, even with hysteresis.

Local standalone CPU preview and contract probe used exact final policy,
test and preview Git blobs with minimal math/volume-helper subset.
g++ C++17 -O2/-O3 -Wall -Wextra -Werror (preview -fopenmp).
8212 assertions PASS: policy caps, monotonic budgets, hysteresis,
perspective/ortho/relative projection and uncertain small viewport.
128x160 CPU preview, frozen t=2.1, yaw .3, side-lit, mobile policy:
zoom 1/3/8 -> projected 242.425/80.8083/30.3031 pixels,
tier 3/1/0, primary 64/29/18, shadow 2/1/1. Eight zoom positions plus
reverse GIF. Stateless preview demonstrates selection, not hysteresis.
Example: ./flames picture 2.1 .3 frame.ppm 128 1 .72 2 128 4 1 2 3.
Source HEAD 44608ef8 had no push/pull_request workflow runs when queried.
Native fixture registered, not executed. Full CMake/CTest, MSL/GLSL,
GPU/Studio/GLES/A05s NOT RUN. No FPS, smooth visual transition or measured
GPU selection claim. Next: native shader acceptance, cross-tier blending
or filtered continuous detail, GPU timing-driven quality controller.

## Stage 3Q — continuous optical LOD (partial)

ScreenQualityPolicy::continuous (default false) selects continuous detail
0..3 through stateless smoothstep ramps around each screen-size threshold,
with transition=.20 relative half-width. Discrete hysteresis remains the
default separate policy; continuous selection does not use history.
The decision returns detailLevel and ceil(detailLevel) as its upper tier.
CPU sampleContinuous/marchContinuous blend adjacent optical samples
(density, scattering density, emission, temperature and velocity) before
the ray integral; integer levels use one unchanged evaluation. CPU shadow
detail remains capped at 1. marchPlannedContinuous uses the same coefficients.
Parts that only exist at the higher tier fade in via interpolation.

GPU compileGpuProgramContinuous packs conservative upper-tier bounds and
all active upper-tier parts, stores fractional detail in existing header
x, and encodes minDetail in bits 16..17 of flags.x; low 16 bits retain the
part mask. Shared GPU sampler evaluates lower and upper tiers with the
original masks, then blends optical/scatter fields. GPU ray bins use the
upper bounds; gas path remains unchanged. Hybrid gas remains a single
contribution, not blended twice. No GPU record or uniform size growth.
Fractional evaluation can cost two field evaluations per primary sample
(and GPU shadow sample); this is a reference cross-tier blend, not cheap
per-octave filtering. Sample positions/budget can still change with
projection; full rendered-image continuity is not guaranteed. Default
continuous is disabled even for mobile; opt in only after measured cost.

Local exact hashes for six changed files (Field, packed data, screen policy,
ray planner, preview, continuous test header) matched branch. Standalone
minimal math/volume-helper subset, g++ C++17 -O2/-O3 -Wall -Wextra -Werror
(preview -fopenmp). 154226 continuous assertions PASS (36504 position/time/
adjacent-tier combinations, optical midpoint, endpoints, masks, packing,
caps and planned budget); previous screen contracts 8212 and ray planners
11443 PASS. Native fixture registered but not executed. Three 96x120 stills
at forced levels 0/.5/1, t=2.1, yaw .3, side-lit, mobile policy 57 primary/
2 shadow steps; seven 80x100 frames at fixed level ramp 0..1, 64 primary/
5 shadow steps, reverse loop. Actual CPU Field::marchContinuous. Same
camera and time within each comparison. Preview:
./flames picture 2.1 .3 frame.ppm 96 1 .72 2 64 4 1 3 1 .5
Argument 11=3 enables continuous mobile, optional arg 13 forces level.
Control capture after final logging-only change was byte-identical.
Source HEAD 1c576ad0 had no push or PR workflow runs when checked.
Native build/CTest, MSL/GLSL compile, GPU parity, Studio, GLES/A05s NOT RUN.
Next: native shader validation, actual GPU timing controller using
measured completed timestamps, optimize blending to avoid double field
cost, graph/scene and mobile integration. No visual acceptance.

## Stage 3R — routed completed GPU scope quality feedback (partial)

Optional RenderSettings::timingQuality and timingQualityKey enable a
bounded owner of times (engine/fledge/volume_times.fdg). A stable nonzero key identifies
one effect/view; a renderer tracks at most eight contexts and at most
one outstanding query per context. The existing Device
GpuScopeTimingRouter owns the raw scope result stream. Start the scope
outside the render pass immediately before beginCompute, end after
endCompute, cancel rejected dispatches, release/reset tickets when a
context/renderer retires. No new GPU storage, uniforms, readback or
blocking wait. Whole-frame timing, CPU time and synthetic zero are never
substituted. Unsupported/nested scope rejection, missing samples or
context exhaustion retain available authored/screen limits (previous
reductions are held for an existing context). Use one draw per key per
submission fence for meaningful per-effect scope measurements.

TimingQualityGovernor accepts positive finite valid completed samples
with increasing submission fences, default maximum age 16 submission
fences. EWMA .25; decrease after 2 consecutive accepted filtered samples
above 112% of target, increase after 6 below 78%. Reset evidence on rung
change, stale ticket or extent change; preserve reduced rung on resize.
Five rungs 0..4, steps fractions 2/8,3/8,4/8,6/8,8/8; shadow caps
0,1,2,4,8 and detail caps 0,1,2,3,3. Default target 2 ms per volume
compute scope, not whole-frame FPS. Screen policy explicit minSteps
floor and authored minimum active tier for a pure effect are preserved
without exceeding selected screen limits. Timing feedback caps the
requested screen detail; it does not rewrite screen hysteresis history.
Quality jumps between discrete controller rungs; optimized fractional
octave blending and true frame-time budgeting remain pending.
Settings disabled by default; caller must opt in and own key lifecycle.
Use releaseTimingQuality(key) outside active draw; diagnostic pointer
timingQualityStats(key) is borrowed. Do not equate admission budget
with guaranteed timing.

Verification: exact Git blobs matched locally for
SpectraFunctionalTimingQuality.h (4bfb2929), ScopeQuality (36fca11a),
existing GpuTimingRouter.h (5d94a79b), test header (1a6e7895),
trace example (31a4f7ca) and final preview (1a5f1a57).
Standalone C++20 -O2 -Wall -Wextra -Werror, real router with deterministic
fake backend, 8126 assertions PASS. Includes completed fence, duplicate,
invalid/expired samples, recovery, caps, two independent contexts,
legacy scope preservation, refusal, cancellation, resize and reset.
Native fixture registers test header, not executed.
Synthetic trace (48 rows, two-frame artificial latency, a sample per
frame after latency; not the router's actual sampling cadence) runs
4/2/1 ms input phases: budgets 64->48->32->24->16 on frames 4/6/8/10,
holds through frame25, restores 24/32/48/64 on 26/32/38/44.
Three 96x120 CPU Field::marchContinuous fixed-bin stills use same t=2.1,
yaw=.3, side-lit optics; manually forced detail/steps/shadows
3/64/2,2/32/2,0/16/0. Previous minimal math/volume-helper subset, not
full native checkout. Final logging-only preview change byte-identical
for rung0. No GPU capture or real load trace.
Source HEAD 9a5481bc showed no push/PR workflow runs when queried.
Native build/CTest, native Metal/Vulkan scope support, shaders, GPU
execution, GLES/A05s, graph/Studio and skill catalog generation NOT RUN.
Skill updated. No merge or publication. Next: native shader and timing
acceptance, avoid two full evaluations in continuous LOD, integrate
scene/graph/editor and measured mobile budgets.

## Stage 3S — filtered single-traversal continuous LOD (partial)

Existing CPU analytic support helpers and shared Metal/GLSL sampler now
accept fractional detail. Clamp(level-octave,0,1) scales octave weights,
sheet folds/vortex/tear, branch activation, billow erosion, plume edge
deformation, iso-front network/cavities, shared transport, thermal noise
and extra part strength. Integer tiers use a single path (floating-point
coefficient rearrangement may round differently from pre-3S code).
Field::sampleFiltered and marchContinuous(...,light,true) evaluate the
field once per sample; marchPlannedContinuous supports the same flag.
Existing sampleContinuous remains the two-tier optical blend reference.
This is a morphological approximation, not an equivalent interpolation
of density, emission or normalized velocity.

RenderSettings::filteredContinuousLod is opt-in. When enabled it filters
fractional levels >=1, retaining two-tier reference for 0..1; experimental
filteredFirstTransition=true allows all levels. GPU shader flag uses
bit16 of packed header global mask word, lower 16 bits remain masks.
No new GPU buffers, part stride or uniform layout change. Conservative
upper-tier packed bounds remain valid for filtered amplitudes. Both
functional and hybrid shader paths use the shared sampler; gas unchanged.
No native shader compilation or GPU execution in this stage.

Standalone verification: exact local CPU Sheet (8c2e1d22), Optics
(65dbf35c), Transport (b1ec74d6), Volume (e7c8e84c), Lighting (ae58ffe5),
unchanged fire preset (6e5dc776), test header (6c33c991) and benchmark
(91f908e5) Git blobs verified. C++17 -O3 -Wall -Wextra -Werror with
minimal Math3D/VolumeGrid subset, not full checkout. 473386 assertions
PASS: integer endpoints between current modes, nonnegative optical
coefficients, masks, part activation, invalid LOD and sampled continuity.
70227 fractional sample comparisons: field RGB-sum relative L1 errors
at .5/1.5/2.5 = 1.0946/.1244/.0560; density L1 .2712/.0237/.0071.
Max sampled density delta at integer+0.0001 = .001028.
Single-thread field microbenchmark median five runs x 348480 samples:
reference/filtered ms .5 459.50/301.21; 1.5 650.59/337.40;
2.5 685.57/360.18 (1.526/1.928/1.903x). Not GPU time or FPS.
Six 128x160 CPU ray-marched stills at t2.1, yaw .3, 96 uniform steps,
2 shadow steps, same side lighting/exposure; local reference driver
uses exact Field and preset but is not the repository preview executable.
Mean RGB display error /255 .008583/.001438/.000446, max channel
difference 129/31/9. Seven frames 1..3 and reverse with fixed camera
and time. First transition remains reference by default in filtered
mode because of large localized flame differences. Native test fixture
registered not executed; full CMake/CTest, Metal/Vulkan shader compile,
GPU timing, GLES/A05s and skill catalog NOT RUN. No visual acceptance.
Next: native shader acceptance, GPU cost/quality comparison, improve
first-transition filtering or preserve reference, graph/scene/editor.

## Stage 3T — conservative spatial function culling (partial)

The existing shared functional/hybrid HDR sampler can optionally skip
packed parts using a 4x4x4 spatial broad-phase. CPU SpatialIndex builds
64 uint64 candidate masks from conservative packed-part AABBs, with
world-scale floating-point padding and normalized cell-boundary padding.
Queries occur at the post-transport point (hybrid backtrace occurs
before shared transport). The original per-part normalized bounds test
remains authoritative. Out-of-domain/nonfinite queries fall back to
all parts; selected bits are visited in increasing packed order.
The shader uses two uint32 words reconstructed from four exact numeric
16-bit float lanes, without requiring shader uint64 or bitcast NaNs.

RenderSettings::spatialFunctionCulling defaults false. If enabled,
normal admission skips grid build below 24 active functions and rejects
mean cell occupancy greater than 50% of active count. These thresholds
are provisional CPU-informed heuristics, not measured GPU crossover.
forceSpatialFunctionCulling together with spatialFunctionCulling
overrides admission for diagnostics (invalid grids still fall back).
The table uses two metadata float4 rows and 64 mask rows, appended
after actual packed parts, selected by bit17 of header global mask word.
Existing 128-byte part stride, low16 masks, bit16 filtered LOD,
pure/hybrid headers and gas-only behavior remain intact. Each
persistent slot reserves an extra 1056 bytes even when index inactive;
three slots add 3168 bytes; total logical capacity 30528 bytes.
Only active indices upload the extra rows. No new GPU buffer binding.

Local exact blobs verified: index cfbb5f82, packed program a3a1b8ac,
contract header acc09f38, benchmark 3f461ad4, preview 75a0b197,
plus existing CPU Field/shape/transport/lighting/preset blobs. C++17
-O3 -Wall -Wextra -Werror, minimal Math3D/VolumeGrid subset, not full
engine. Final 2023611 assertions PASS; 63 program configurations from
three definitions, three times and seven detail levels, grid boundary
and packed bit coverage, large coordinates, invalid input and
admission. Standalone benchmark uses 262144 interior points per
configuration, five alternating single-thread runs and median times,
excluding build cost and actual optical sampling. First run:
fire13 3.0 mean candidates vs 13, full/index 6.274/9.938 ms;
sparse64 1 vs 64, 21.224/6.133 ms; dense64 64 vs 64,
57.318/87.709 ms. Final repeat 5.785/9.464,20.490/6.060,
55.590/86.473 ms. Broad-phase exact hit masks matched at every point.
No GPU performance inference.

CPU diagnostic preview independently selects per-cell Field subsets
using the packed index, comparing full sample coefficients and rendering
with the same lighting/integration. One camera/time, t2.1, yaw .3,
filtered LOD2.5, 96x120, 64 primary and 2 shadow steps:
1043786 optical comparisons, zero mismatches; output images identical
byte-for-byte. 737280 primary samples, average 4.034835 candidates
including out-of-domain fallback. The workload map is diagnostic only.
This CPU method is not the native shader and does not prove hybrid
GPU parity. No visual improvement is claimed for a culling-only stage.

Native fixture registered but not executed. Source HEAD 8bd1fdb5 had
no push/PR workflow runs when checked. Full engine, native CTest,
Metal/Vulkan compilation/execution, actual GPU timing, Studio,
GLES/A05s and skill catalog generation NOT RUN. No merge or publication.
Next: native GPU acceptance and timing-based admission, validate hybrid
and continuous LOD combinations, then scene/graph/editor integration.

## Stage 3U — bounded multi-effect functional batch (partial)

GpuVolumeRenderer::drawFunctionalBatch takes an array of BatchSource
(borrowed definition pointer, seconds, fractional level, filtered mode).
Compile resolves independent GpuPrograms, discards only inactive programs
and rejects invalid inputs or capacity overflow atomically. Maximum
8 requested sources, 128 active packed parts and 64 masks across sources.
Directory uses three float4 rows per effect: padded world lo/part row,
hi/mask row, luminous flag. Embedded pure-functional headers and
128-byte parts preserve local time, transport, LOD, independent mask
indices, thermal and absorption parameters. No per-effect spatial table.
Batch variant reuses common sampler with part/mask offsets; the original
single and hybrid wrappers use zero offsets. Effect-level conservative
box rejection precedes sampling. One fieldAt adds all independent optical
coefficients before the existing HDR integral (including shadow queries);
shared Material extinction/scattering, lighting and render settings apply.
Adaptive ray bins use effect boxes rather than individual parts.
No whole-effect image sorting or separate gas solver.

One shared compute dispatch per accepted nonempty batch (source design,
not native execution evidence), one HDR target. Separate lazily allocated
batch slots use existing allocation ledger and submission-fence lifecycle.
Max 1090 part float4 rows (17440 bytes) + 64 GpuMasks (3072 bytes):
20512 logical bytes per slot, at most three slots (61536 bytes), excluding
HDR/RHI overhead. Existing single slots unchanged. No new resource binding.
Only used rows and mask records uploaded. A distinct optional batch
timingQualityKey caps shared primary/shadow budgets from completed
scope samples; per-effect detail stays authored. Caller selects explicit
source levels/filters. Enabled screenQuality, spatialFunctionCulling
or global filtered LOD flags rejected for this path. Automatic scene
discovery, screen tiles, per-effect spatial tables and quality decisions,
multi-gas/hybrid batching and Studio integration remain pending.
GPU compute admission remains existing Metal/Vulkan-only contract.

Verification: exact local Git blobs for new Batch header (079c7c90),
contract test (02240ac6), preview (d35ad4f9), existing Field
(e7c8e84c), GpuData (a3a1b8ac) and fire preset (6e5dc776) matched.
Standalone C++17 -O3 -Wall -Wextra -Werror with previous minimal
Math3D/VolumeGrid subset, contract header with isolated main:
44608 assertions PASS, including two distinct local times, transforms,
LOD and masks, directory/payload offsets, summed optical samples and
directory containment, coincident integrals, invalid edits and capacity
rejection. CPU oracle uses full chosen detail for shadows (unlike
single-field CPU shadow cap); no GPU parity claim.

Preview C++17 -O3 -fopenmp -Wall -Wextra -Werror, three overlapping
fireNetwork instances, 39 parts, 3 masks, packed used size 5792 bytes.
144x108, t2.1, fixed camera, ambient only, common 128 midpoint steps
versus independent 128 steps per effect. Actual primary steps:
1990656 common vs 5971968 separate. Each common sample may evaluate
multiple effects; no 3x speed or FPS inference. Two opposite whole-effect
composite orders differ on 1139 pixels, max channel difference 85/255.
Common vs forward/reverse order differs on 370/1117 pixels respectively.
Source preview supports modes 0 common / 1 reverse-index / 2 forward-index.
Output still stylized; not a visual acceptance stage.

Native fixture registered, not executed. Full CMake/CTest, Metal/Vulkan
shader compile and execution, GPU timing, scene/Studio, GLES/A05s and
skill catalog NOT RUN. No merge or publication. Next: native shader
acceptance, conservative per-camera screen tile admission and shared
scene-level scheduling; then automatic per-effect quality and actual
device measurements.

## Stage 3V — camera-local batch screen tile culling (partial)

Optional RenderSettings::batchTileCulling builds a fixed 16x16 normalized
screen grid per camera from each active packed directory AABB. Each tile
holds a compact 8-bit source mask. Projects all eight corners in the
same world VP as the ray kernel, pads for cancellation plus one tile
and two pixels. Ambiguous eye-plane, nonfinite or extreme world positions
include every tile for that source. Renderer checks inverse matrix
residual in both directions <=1e-4; otherwise tile lookup is disabled.
These are conservative engineering guards, not a proof of GPU
floating-point equivalence. CPU tests cover ordinary perspective/ortho
and both Y directions. No frustum/depth rejection of shadow sources.

64 float4 rows (1024 bytes) appended after used batch records; header
row0.w stores table offset, zero disables. Maximum part rows increase
1090->1154; slot total 21536 bytes, three slots 64608 bytes excluding
HDR/RHI overhead. Existing single slots and resource bindings unchanged.
The shader reads one tile mask after receiver shadow evaluation, skips
primary integration for empty tiles and filters functionalBatchMasked
only for the primary ray. Shadow and receiver sampling use full masks;
ray occupancy and nonempty sample positions unchanged. Full-screen
compute dispatch and HDR copy still occur; not tile-dispatch compaction.

Existing screenQuality is now supported for batch: each source uses
stateless projected-size LOD selection with its authored level as cap.
Shared primary/shadow cap is max selected request across active input
sources, then optional existing timing governor can reduce counts
(respecting screen minSteps). No stable per-source hysteresis; one
shared screenQualityState pointer rejected. Per-source filter flags
explicit; batch still rejects global filtered settings/spatial index.
Screen selection can remove high-tier-only parts; source levels also
affect shadows, not a tile-culling parity operation. No automatic
discovery of scene entities or batching beyond existing 8/128/64 caps.

CPU BatchField now compacts inactive sources to same directory order,
stores original source index in directory row3.y (relative to a
directory entry: third row), accepts candidate mask for primary sample
and march; shadow lambda always uses the full field.

Exact local Git blobs verified: Batch (277411ae), BatchTiles (4516be97),
ScreenQuality (c2ad692a), contract header (e3c1921c), preview (b9974eb6),
existing GpuData (a3a1b8ac), Field (e7c8e84c), preset (6e5dc776).
Standalone C++17 -O3 -Wall -Wextra -Werror with minimal Math3D/VolumeGrid
subset, 256562 tile assertions PASS plus 44608 previous batch assertions
PASS. Ray/AABB coverage tested at 321x199 for perspective/ortho and Y
flip, packed rows, all eight bits, uncertain projections, inactive
compaction, shared budgets and full-shadow masked-primary equivalence.

Preview C++17 -O3 -fopenmp -Wall -Wextra -Werror: 6 sources, 78 parts,
144x96, fixed camera/time and LOD2.5, 96 primary/2 shadow samples,
13,824 pixels exact alpha/radiance and display bytes. 197/256 occupied
tiles, 3186 empty pixels (23.046875%). Full/filtered primary steps
1327104/1021248, source visits 7962624/2192832 (-72.4609375%).
CPU oracle comparison counts primary source visits before source-level
bounds checks, excludes shadow costs, GPU costs, and full-screen
dispatch overhead. No FPS inference. Workload map shows tile mask
population; no aesthetic improvement claimed for culling-only stage.

Native fixture registered not executed. Full CMake/CTest, MSL/GLSL compile,
native GPU, timing, scene/Studio, GLES/A05s, skill catalog NOT RUN.
No merge/publish. Next: native shader acceptance, scene entity admission,
per-source quality history, compacted tile dispatch or measured GPU
admission and actual mobile timing.

## Stage 3W — bounded scene functional scheduling (partial)

SceneFunctionalScheduler owns a native registry (up to 256 definitions)
and complete visible presentation snapshots (up to 4096 sources).
Stable identity plus effect/revision preserve age; changed effect/revision,
detach/reappearance restart. Pose translation/uniform scale update without
restart. Definitions are shared at registry level. Render-owner clock
advances by min(dt,.1), clamps elapsed evaluation at kMaxTime (one day);
no simulation authority. Failed/oversized snapshots clear active entries
fail-closed. Registry survives snapshot clear and is explicitly unregistered.
Cached authored-tier bounds are rebuilt after sync/positive tick,
grouped by 32-unit world cells whose AABB contains all member bounds.
Per-camera projection uses cells as a visible-priority broad phase,
not definitive occlusion/shadow culling. Score considers authored
priority, projected size, actual viewport coverage and distance; visible
candidates rank before offscreen reserve contributors, stable identity
breaks ties. Each camera still traverses/ranks cached candidates; no
sublinear index or fairness claim. Offscreen source priorities are
approximate; deferred sources retain age but contribute neither density
nor shadows for that view. No overlapping multi-batch fallback.

Stateless per-source screen LOD (enabled in scene default settings),
respect authored level and common max selected primary/shadow request.
At most one batch, 8 effects/128 parts/64 masks; invalid/inactive/
deferred/admitted counts plus world-cell statistics. Timing controller
may reduce shared counts, new batchMinPrimarySteps preserves explicit
floor even when screen selection was already resolved by scene owner.
Caller owns stable timingQualityKey; statistics are last composed view.
Optional tile/ray-bin settings remain explicit. No new GPU storage ABI.

SceneVolumeWorld reuses GpuVolumeRenderer::drawFunctionalBatch after
existing gas composition and before depth-aware particles. Native
ClientFx and StudioSpectraSources expose registerFunctionalVolume,
unregisterFunctionalVolume, setFunctionalVolumeSettings and
functionalVolumeStats. Their existing visible SpectraSource collection
routes matching registered effect names before graph loading, with
translation/uniform scale and revision. Native registration required;
no JSON codec, graph authoring, inspector controls or parameter overrides.
Overrides unsupported (sources with nonempty overrides skipped).
Existing visibility, flat-map and client quality admission retained.
LENS secondary-camera callback integration is not added here.
Gas/functional overlap remains approximate across the two paths.
No new ECS component or genre-specific systems.

Verification: exact local scheduler c25f55c0, test 85ca01c8, preview
e035c101, Batch 277411ae, BatchTiles 4516be97, ScreenQuality c2ad692a,
GpuData a3a1b8ac, Field e7c8e84c and preset 6e5dc776 hashes.
Standalone C++17 -O3 -Wall -Wextra -Werror with prior minimal
Math3D/VolumeGrid subset; 64 scheduler assertions PASS (lifecycle,
coverage, caps, deterministic selection, 4096 sources/two cameras,
retained deferred age), 301170 batch/tile regression assertions PASS.
Preview C++17 -O3 -fopenmp -Wall -Wextra -Werror: 4096 sources on
64x64 world grid, 64 cells, each view 1 visible-priority cell,
25 visible-priority sources, 8 admitted, 4088 deferred, 104 parts,
8 masks, LOD2.5/64 primary/2 shadow. Distinct source sets, t=2.1.
CPU cold plan 8.159 ms; mean of 50 cached camera plans .311 ms;
excludes sync/advance, rendering and native submission, not GPU/FPS.
Two 144x96 actual BatchField CPU captures with tile masks, map from
selected.csv. Not native ECS/GPU rendering or photorealistic acceptance.

Native fixture registered not executed. Full CMake/CTest, client/Studio
compilation, native shader/device acceptance, LENS, GPU timing,
GLES/A05s and skill catalog NOT RUN. No merge or publication.
Next: functional asset codec/graph/Studio authoring, native acceptance,
per-view keys/history, larger scene admission and fairness, measured
mobile performance.

## Stage 3X — functional asset and Graph v2 authoring (partial)

Functional asset v1: root format="aiverse.spectrafx.functional-volume",
version=1, asset={definition,priority,level,filtered}. Definition contains
bounded parts/masks arrays and common transform/time/transport. All
current authored fields have a shared read/write descriptor, named
shape enums, round-trip float precision, uint32 seed/mask fields.
Missing optional values use native defaults; definition and parts
required. Unknown/duplicate keys, malformed numeric tokens, wrong
types/ranges, invalid references, count overflow fail atomically. The
existing engine Json syntax extensions (comments/trailing commas) remain;
codec validates number tokens itself and avoids Fixed conversion.
SceneFunctionalAsset type separated from scheduler.

Pure Graph v2 FunctionalVolumeOutput node holds the complete v1 asset
in properties, one output, no links or parameter overrides; mixed
gas/particle graph rejected. Shared presentation compiler returns
functionalVolume/functionalAsset explicitly; legacy particle bake rejects.
Shared authoring catalog and graph edit newFunctional(preset) use existing
draft/validation/save infrastructure. Generic property JSON editing only,
not a specialized interactive function/mask/curve editor.
Six authored native presets (fire, smoke, explosion, fog, cloud, magic);
existing examples alias native fire definitions. No separate solver,
textures or baked sequence. Presets are starting points, not accepted
realistic VFX.

Client/Studio existing visible SpectraSource routes: native registration
takes precedence, then fx/functional/<name>.functional.json, then
fx/graphs/<name>.vfx.json when standalone reader does not return a file.
512 KiB limit, existing name/path checks. File definitions removed on
match/project reset; no hot reload or package export closure guarantee.
Existing visibility, flat-map, scale and quality restrictions retained;
named overrides unsupported. Native Studio preview source reuses
GpuVolumeRenderer batch path and timeline; 96 primary/2 shadow cap,
material extinction 3.8, play/pause/step/seek/restart/clear; no replay/
checkpoint or particle burst. Native device admission is not execution
verification. Web UI creation/typed inspector integration and actual
interactive preview acceptance remain pending.

Standalone exact JSON core headers/source (0ae6c6b9/0b1ccb5b), codec
(43ca0020), graph (a48a91a8), asset type (05d918be), presets (97fb242b),
test (fadd7d56), scheduler (3a0392e5) and preview (2d9e9909) verified
against GitHub. C++20 with prior minimal math/VolumeGrid subset and
Fixed declaration stub, unused Fixed functions removed by linker GC;
no full engine checkout. 1262504 contract assertions PASS, including
631176 paired optical samples across 6 presets, 4 times, 7 LODs and
3757 positions, bit-identical coefficients and round-trip JSON,
malformed/duplicate/unknown fields, mask refs, all shapes, max uint32
seed and min positive float. 301234 previous scene/batch/tile assertions
PASS after asset type move. Six 128x128 actual CPU Field captures
from serialized Graph JSON, 128 primary/3 shadows, automatic framing,
explosion t=.45 and others t=2.1; contact sheet upscaled for display.
Compact standalone asset sizes: 11300/2231/16602/4021/7093/5910 bytes
respectively. Export example verified fire output byte-identical.
Full engine/CTest, client/Studio/editor/web compilation, GPU shader
compilation/execution, A05s, package closure and catalog NOT RUN.
No merge/publish. Next: typed functional part/mask/timeline inspector,
web controls, actual native preview and GPU/scene acceptance.

## Stage 3Y — functional Studio inspector (partial)

Existing SpectraGraphCanvas gains a New functional graph preset selector
(fire/smoke/explosion/fog/cloud/magic). A pure FunctionalVolumeOutput
graph uses SpectraFunctionalInspector rather than a generic node topology
canvas. Three tabs expose global settings, functions and masks.
Immutable draft helpers fill native defaults, preserve unrecognized
properties for native rejection, add/duplicate/remove up to 64 parts
and 16 masks, and remap every part/global bit reference on mask deletion.
Typed numeric, vector, enum and boolean controls; smoothstep plots for
native begin/peak/end/peakAt curves with peak-time slider. Local XY/XZ/ZY
schematic with drag-center, zoom and numeric radii. It is not a real 3D
gizmo, density-field viewport or arbitrary curve-key editor. The authored
activity estimate counts possible time/LOD-active parts, not GPU work.

Apply uses native fx_graph_edit replaceFunctionalProperties through
functional::replaceFunctionalProperties: copy graph, replace selected
output properties, compileFunctionalGraph, commit only on success.
Node position and other graph metadata remain unchanged. Graph history,
draft and published save remain owned by existing panel. The existing
Native Studio HDR dock and timeline provide Reload/Auto-reload,
Play/Pause/Step/Seek; no new renderer. Functional preview status reports
packed active/total parts, mask count, authored LOD and 96/2 primary/
shadow caps, plus existing HDR submission/allocated memory status.
These are not measured GPU timings. Local draft editing is not live
GPU rendering until validated apply and reload.

Verification: exact TS model a081b22e and test 1aabd69f matched GitHub;
standalone tsc strict/noUnusedLocals/noUnusedParameters ES2022 noEmit
PASS. Node 22 --experimental-strip-types --test: 5 tests PASS,
including exhaustive 1,048,576 combinations of 16-bit mask and removed
index. Registered in test:graphs, full suite not executed. Exact native
graph helper 0f08b2cd, test header 12237e23 and existing Json.cpp
0b1ccb5b hashes matched. Standalone C++20 with prior minimal math/
VolumeGrid/Fixed dependencies, strict warnings and linker section GC:
1,262,511 assertions PASS, including successful inspector commit,
unchanged node position and atomic invalid-reference/ID/type rejection.
CPU A/B capture at 128x128, time 2.1, from original fire Graph JSON and
model-edited JSON. Added one inverted box mask and set its global bit;
13 functions unchanged, 1->2 masks; 1,237 display pixels changed.
Actual C++ asset_preview binary from Stage 3X, same framing/time/lighting;
not a native UI screenshot or GPU capture.

Full checkout and React dependencies absent in local environment;
full Studio web tsc/Vite build, native editor/client/Studio compile,
CTest, browser interactions, GPU shaders/device preview, A05s and skill
catalog NOT RUN. No merge or publication. Next: native acceptance first,
then 3D gizmos, continuous live preview and mixed functional/gas/particle
graph editing with measured GPU performance.

## Stage 3Z — mixed presentation, live authoring and secondary views (source)

One independent FunctionalVolumeOutput can coexist with existing gas and
particle nodes. splitFunctionalGraph verifies envelope, unique IDs/outputs,
one functional output and absence of cross-domain links; it validates
the standalone asset and delegates remainder compilation to the existing
presentation graph compiler. Mixed authoring operations addFunctional,
addParticleBranch and addVolume, with whole-presentation validation on
replaceFunctionalProperties. Pure functional graph behavior remains strict.
Client and Native Studio no longer discard other branches when loading
a functional graph. Existing particle parameter schema belongs to the
particle branch only; functional coefficients remain authored.

For a colocated gas + functional source, SceneVolumeSource borrows the
functional asset at admission; VolumeInstance owns the placed definition,
applies its gas attachment translation policy, advances analytic age on
accepted gas ticks and uses existing drawHybridContinuous. Unity density/
emission weights, zero heat gate/backtrace for independent authored
branches; shared gas material/lighting. Other functional sources still
use the scene batch scheduler. Gas instances remain bounded by existing
capacity. Different gas instances and particles are not part of one
global optical integral. No new shader layout or solver.

Studio mixed graph canvas retains the specialized functional inspector.
Local 3D support gizmo projects three authored axes, permits translation/
radius edits with bounded axis math and orbit angles. This is a separate
schematic, not a gizmo drawn inside the native density viewport.
Live apply is opt-in, debounced 450 ms, native validation before publishing
draft changes. Existing Auto-reload sends preserveTime, and native
StudioSpectraPreview swaps only the functional definition if the remaining
graph and GPU options are unchanged; preserve clock, playback and other
runtime branches. Otherwise perform existing full load. Native preview
uses mixed gas/functional integration where applicable. No direct
cross-domain graph links, no checkpoint/replay support for volume graphs.

Managed unrestricted LENS secondary cameras register the existing
PRISMA scene HDR contributor after forward geometry and before resolve.
Reuse the prepared primary visibility snapshot and simulation state, no
extra tick. VolumeViewRenderers owns primary and up to four secondary
renderers, uses existing fence retirement/ledger and live camera keys.
Camera-local functional scheduler and HDR target; no change to scene
batch 8/128/64 caps. Restricted visibility masks and depth-aware particles
in secondary cameras are deliberately excluded. No forced HDR settings.
This is source integration, not native execution acceptance.

Verification: exact local functional graph d3883ff1, model 5f1d6472,
C++ test 9dd65f8b and TS test 82154bb9 hashes verified. Standalone
C++20 -O3 -Wall -Wextra -Werror with prior minimal dependencies and
Json.cpp exact 0b1ccb5b, linker section GC: 1262522 assertions PASS,
including 11 additional mixed split/append/edit checks. Strict standalone
TS model typecheck and six Node22 tests PASS (includes 1048576 mask
remaps and local-axis transformation tests). CPU preview changed inverted
box mask center X .48->.03, radius X .5->.35 using exact TS model;
128x128 at t=2.1 using existing Stage3X asset_preview, 1677 changed
display pixels. Not a native GPU or mixed-gas capture.
New full-engine mixed presentation and view ownership fixture registered,
not executed. Full CMake/CTest, React/Vite, native host and LENS,
Metal/Vulkan shader compile/execution, actual Studio live preview,
A05s timings, package closure and skill catalog NOT RUN.
No merge/publish, photorealistic acceptance or production-ready claim.
Stop further feature expansion before native acceptance. Explicit
remaining limitations: native viewport overlay, secondary depth-aware
particles/restricted audiences, cross-domain links and larger batching.
