# fledge-render — handed on to Codex

2026-12-29. Owner so far: the render thread. Everything ready is in `claude/project-thread-85kgdi` (the shared port branch, target `6.0.0`). What is half done is on
`claude/project-thread-nbcijd`, in its last commit only. No pull request is open, the port does not go to `main`, and nobody sets the tag 6.0.0.

The port as a whole: `docs/agent-handoffs/fledge-port-for-codex-2026-12-29.md`. Read first: `docs/fledge-in-engine.md` (rules), `docs/fledge/render.md` (every part, what differs, what is slower), `docs/features/fledge-render.json`,
the newest `docs/agent-handoffs/fledge-render-*.md`.

## What the owner has decided

- All of the engine and its shaders move to Fledge, no C++ of our own stays. The release waits for all of it.
- First port, then speed: slower places are noted with numbers in `docs/fledge/render.md` ("Slower"). Before 6.0.0 nothing may be slower than the C++ was.
- Nothing is dropped. C++ that only tests call is ported too.
- Look first whether `packages/` or `std` of `chromealex/fledge` have it. No copies of algorithms in the engine; what is missing goes into the package by a pull request
  there, and own ones may be merged once their checks pass.
- No joints between C++ and Fledge that would go away again: Fledge calls Fledge. A part may land before its callers, checked by a test of its own. Its headers then get a line in
  "Ready, waits for its callers" of `docs/fledge/render.md`, only when the whole file is written. The old C++ goes with its last caller.
- Every stage has a handoff, pushed with it. Every report to the owner says both percents of `python3 tools/fledge/progress.py HEAD`: moved, and written.

## What this area is

`engine/render` without FBX, the passes of `Renderer3D*`, `Prisma*`, `Rt*` and `GpuScene*` (docs/fledge/passes.md), without STRATA (docs/fledge/core.md), without the graphs of
shaders (docs/fledge/view.md). Shaders themselves are Fledge in `engine/compute/shaders`: do not port them a second time.

Done: LUMA with all its parts, light from walls, probes, lamps, MACRO, shadows in pages, cameras, textures, models but the class `Model`, walks, wind, relief, the scene of rays, sprites,
scans, the ground around the eye. `python3 tools/fledge/progress.py --left` lists what no list calls ready.
A file that calls `nemi_fdg_*` everywhere is often only a cover and may lack nothing but its line in the list.

## Half done: materials of the ground

On `claude/project-thread-nbcijd`, five files of `engine/fledge`. The compiler takes them. **Not compared with the old code; only `ground_map.fdg` has a test.**
Not in any export, not in the list of ready files, no documentation.

| File | Takes the place of |
| --- | --- |
| `ground_map.fdg` | `engine/world/TerrainControlMap.h` |
| `ground_atlas.fdg` | `TerrainControlMapRhi.h`, `TerrainControlAtlasPool.h`, `TerrainControlFarPages.h`, `TerrainControlFarPool.h`, the pool of origins in `TerrainControlPbrBinding.h` |
| `ground_fine.fdg` | `TerrainControlMacroProfiles.h`, `TerrainControlMacroGrains.h`, `TerrainControlMacroRelief.h`, `TerrainControlAppearanceChart.h`, the pool of relief |
| `ground_pbr.fdg` | `TerrainControlMaterial.h`, `TerrainControlStreamedHeight.h`, `TerrainControlVirtualBinding.h`, `TerrainControlPbrBinding.h` |
| `ground_feedback.fdg` | `TerrainControlVirtualFeedback.h` |

Who keeps a lease in Fledge must `hold` it and `release` it: there are no destructors.

Things to look at when comparing: `ground_pbr.blend_reach` against `heightBlendExtent`; `ground_pbr.dress` leaves the pages out where a far ground needs a texture more;
`ground_feedback._capture` must refuse in the same cases as `readyToSubmit()` of `engine/gfx/fledge/PageFeedback.cpp`: there it is `!pending() && fresh()`, and it uses the fields of `page_feedback.Feedback` directly.

Still to write for this stage:

1. `ground_import.fdg`: `TerrainControlDisplacement.h`, `TerrainControlMacroAssetImport.h`, `TerrainControlMacroAssetPublication.h`, `TerrainControlRasterPackage.h`, `TerrainControlRasterGraph.h`, on `ground_relief.fdg`.
2. `ground_fine_sample.fdg` (`TerrainControlMacroSampling.h`), `ground_fine_rays.fdg` (`TerrainControlMacroRayVisibility.h`). They calculate: ask the rule about GPU twins and SIMD of AGENTS.md.
3. `cast_packet.fdg`: the packets ALPH, ALR2, ALR3 of `LumaGpuAlphaPacket.h`, `LumaGpuReliefPacket.h`, `LumaReliefPacket.cpp`, `LumaGpuTerrainReliefPacket.h`, `LumaGpuTerrainReliefNativePacket.h`,
   `LumaTerrainReliefWire.h`, on `cast_rows.fdg`, which has their words (`LumaCastRows.*` is its cover).
4. `GeometryClipmapSurfaceSource.h`.
5. Tests, comparison, row and section in `docs/fledge/render.md`, lines of ready files, manifest, handoff.

## Then, in this order

1. Texts of shaders in headers: `LumaWeaveHybridMaterialQuery.h`, `LumaWeaveHybridNativeQuery.h`, `LumaWeaveHybridAoNativeOpaqueValidation.h`, `LightShaders.h`, `SubsurfaceShaders.h` and the like. First look whether
   `engine/compute/shaders` has them: then only the callers have to change.
2. `GeometryScene.cpp`, `GeometryScene.h`, `GeometrySceneData.cpp` with the reading of its JSON; the function `prepareStrataOnlySource` of `StrataModelAdapter.cpp`; `MacroSurfaceRayStrataProof.h`. The largest part that is left here.
3. `CameraRenderPipeline.h` and the `Camera*` around it (pools, scheduler, capture, compositor).
4. What draws in `PhysicalSky.*`, `LocalFog.*`, `WeatherVolumes.*`; their numbers are Fledge already.
5. Small pure parts: `Math3D.h`, the addresses of `SunShadowSampling.h`, `uploadRadianceHdr`, `loadOpenExr` (`ExrOpenExr.h`).
6. Go through that list of files once and mark the covers that are whole. The rest of its list has no owner that I know of but the threads named in the documents above.
7. After the port: every "Slower" of `docs/fledge/render.md`.

What a renderer in Fledge has to give to the parts that wait for it: `ao_host.AoRenderer`; `cast_roster.Painter`; the kernels by name for `luma_kernels.LumaTexts`;
a `cast_roster.Bender` (`owner`, `fits`, `bend`, which gives `gi_movers.Posed`) in place of `RtDeformCasterSource.h`.

## Comparing with the old code

The C++ of LUMA, the ground, `GeometryScene` and nearly all else of this folder as it was is commit `2e2043bbab`. What was ported before it: `git log --follow` on its handoff.

    git worktree add "$NEMI_OLD" 2e2043bbab
    FLEDGE=... NEMI_OLD=... NEMI_BUILD=... NEMI_OUT=... python3 tests/fledge/compare/render/run.py page

builds one game for both sides with GCC and Clang and counts the lines that differ. `run.py` says at its top what it needs. `NEMI_BUILD` needs only the five libraries named there, not the engine's programs.

All ten games ran like this on 2026-12-29, GCC and Clang, and no line differs: `ao_layer` 480 games, `ao_host` 480, `luma_layer` 800, `luma_host` 1200, `probe_rooms` 600, `lighting` 40000,
`cast` 3000, `seen` 8000, `page` 4000, `kern` 791 lines. The old side was a plain checkout of that commit. Each takes one to two minutes.

A new comparison is three files and a line in `GAMES`: `NAME.cpp`, `x_NAME_game.fdg`, `NAME.exports`. `page.*` is the shortest example, `seen.*` a large one.

- The C++ draws everything by chance and writes it into one flat list of doubles; the old side acts on it, the new one hands the list to a function of Fledge that reads it in the same order and returns `[f64]`.
  Print one line for each game: its number and a hash. A summary for people goes to stderr.
- `tests/fledge/trace_device.h` is a graphics card that notes every call. Change what it answers in a `Card : TraceDevice` of the game, not in that file: other tests have hashes made with it.
- Also try refusals of the card, missing abilities, spoilt and doubled input: most mistakes were there. Seed again for each part of a game.
- Never two random calls among the arguments of one call, the operands of one `+`, or on both sides of an assignment: GCC and Clang take them in another order.
- End `main` with `std::_Exit(0)`; the libraries do not take their own end well here.
- A call to address 0 means that an export is missing in `NAME.exports` or `more`, or a source in `new`.
- Texture handles, sizes, bytes and the order of calls have to be equal. If the new order is better, write the difference into `docs/fledge/render.md`.
- Objects with a state: play 60,000 frames and look at the memory once.

These programs go when the old C++ is no longer of use; they are in no build.

## Traps of Fledge

- After each merge run `FLEDGE=... python3 tools/fledge/generate.py nemi_fdg` (two minutes; let it finish). The files in `generated/` are not committed. `generated/VERSION` names the compiler; build that commit of `chromealex/fledge`
  and run `fledge fetch --locked` in `engine/fledge`. Then `fledge check FILE`, `fledge test FILE`, `fledge fmt FILE`. `FLEDGE=... tools/fledge/land.sh` merges, generates and pushes.
- Names of structs, functions of exports, tests are global in `engine/fledge`: search before you name. A plain function named like a generic one of another file breaks that one.
  A parameter must not be named like a used file or a builtin (seen only by the generator).
- `xs[a..b]` is a copy. Arrays and plain structs are references, `value struct` is copied. There is no identity of objects: give them an `id: u64`.
- No `==` between structs or arrays, no `let … else`, no `let x = if let …`, no types on the parameters of a closure: write a helper function.
- `array(n, value)` does not take a struct: `map(range(0, n), i => make())`. For `-> !` write `if let _ = f() {…} else e {…}`.
- `int(x)` of a `u64` above 2^31 fails; `u32(x)` of an int variable is refused, of a `long` parameter it works. A negative int stored in `[u32]` or `u8` fails. No `isfinite`: `x-x==0.0`.
- `&&` stands at the end of a line, not at its start.
- A function value in a struct is called through a `let`. A state that calls C through a function value keeps the memory of each call: go through a door (`gpu.fdg`, `gfx::DeviceDoor`).
- A result of an export lives until the call after the next on that thread. A `str` parameter is copied, arrays are not. Fields of a struct cross to C largest first.
- Constants of sin and pow are folded more exactly by GCC than `sinf` calculates: make tables in f64.

## State of the checks

RUN in the cloud, Linux x64: comparisons as written above and in the handoffs of the stages, `fledge test` of the files of each stage.
NOT RUN since the LUMA stages: the full build of the engine, `nemi_tests`, Studio, the client, a real graphics card, MSVC, macOS, iOS, Android, WebAssembly.
