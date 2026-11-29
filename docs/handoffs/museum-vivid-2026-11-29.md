# Museum hall 6: VIVID digital humans — handoff 2026-11-29

Branch `museum/vivid` (worktree `/home/claude/wt-vivid`). It started from origin/museum/geometry 7a73ba8ec.
origin/feature/material-showcase-20261129 is merged in twice: at 821c498c5 (streaming, walk bar, switches) and at 4076e7345 (shadows).
Area rules: AGENTS.md, docs/agents/motionweave.md (VIVID), engine/character/vivid/AGENTS.md.

## Commits
| SHA | What |
|---|---|
| 322db853b | Engine VIVID: full-body figure, eye layers follow gaze, 12 facial targets, HumanIdleFace.h, buildPreview, shared applyHumanCreatorEdit. Renderbench host VividHumans.h. Museum hall 6 module range__vivid.py. Test vivid_human_figure. |
| 80982ed8b | Merge of the integration branch. Hall 6 streaming cell `hall-range`; the humans follow it. |
| b96a7d455 | Merge of the integration branch (museum/shadows: per-light shadow resolution). |
| 255e43311 | Cyclic walk schedule (fixes a jump at a stop at 0). Gallery lights bake 64/48 px cube shadows. Docs and skill. |
| b52084a08 | GroomShape: real-unit, draped procedural groom (opt-in). The busts use it. |
| (this handoff commit) | Manifest docs/features/museum-vivid-humans.json and this handoff. |

## What was reused
- **Authoring:** `vivid::HumanCreatorWorkbench`, which is the document behind Studio Human Creator and the aiversemcp `human_*` tools.
  - Every museum human is a `human_edit` transaction: preset plus DNA keys.
  - The editor's private `applyEdits` moved into the engine as `vivid::applyHumanCreatorEdit`, so MCP and native hosts share one transaction.
- **Assets:** `generateHumanPreview` for the procedural VIVID reference bust: skin/eye/hair shader graphs and layered eye. The rest-channel bake is reused.
- **Facial runtime:**
  - `FaceController` (Tracking, Emotion and Speech layers; `setEmotion`, `setViseme`)
  - `FaceShapeBinding` plus `CpuActorStream` (sparse morph vertex-stream override; works on every backend)
  - `HumanRigBinding` for the jaw and eye joints.
- **Body:**
  - MotionWeave walk generator through `humanWalkPreviewClip` → `render::generateWalkCycle`. Stance feet are baked with `solveTwoBoneIK`.
  - `humanPreviewClip` for the idle: breathing and a weight shift, also with two-bone IK.
  - `render::sampleClip` with weights for walk↔idle blending.
- **Streaming:** the `BenchStreaming` / `SceneStreamingCells` cell state. Retirement follows the GPU fence pattern of BenchStreaming.

## Changes
**Engine (engine/character/vivid, tests in tests/vivid):**
- `generateHumanFigure(dna, groom, material, outfit)` builds a full-body figure on a semantic skeleton:
  - `root > pelvis > spine_01..03 > neck_01 > head`, `clavicle/upperarm/lowerarm/hand_l|r`, `thigh/calf/foot_l|r`.
  - Joints are unrotated. Body and clothing are rigid ellipsoid parts.
  - The shared walk generator and the idle accept it unchanged; the test checks that the walk finds one complete rig and that a stance foot stays planted.
- Iris and cornea are now children of the eyeball. `HumanRigBinding::compose` carries jaw and eye overlays to their descendants, so gaze visibly turns the iris. Before this change only the sclera sphere rotated, which was invisible.
- Procedural facial shapes go from 5 to 12 targets: frown L/R, inner brows up, brows down L/R, eyes wide L/R.
  - Deltas are authored in world units of each part. Before, mesh-local deltas made the blink move by about 2 % of an eye radius.
  - The blink now closes a skin shell over the eyeball. `humanCreatorDefaultRoutes` lists all 12.
- `HumanIdleFace.h`:
  - `humanIdleFace`: blinks, saccades with fixations, and an emotion/viseme cycle into `FaceController`. It is deterministic in time and seed.
  - `humanBustIdleClip`: head turns with holds, a nod, chest and shoulder breathing.
- `HumanCreatorWorkbench::buildPreview(quality, figure?, material)` returns the full asset. Routes come from the document.
- `humanRigidMatrix` is shared; the same helper is private in the Creator.
- `GroomShape {unitsPerMeter, cardHalfWidthMeters, drape}` with `generate(dna, quality, shape)`. The default overload is unchanged, so Creator and tests are unaffected.
  - With a shape, DNA metres become metres for the host's head size.
  - Drape raises the front hairline, sweeps front roots back, keeps rest curves outside the scalp, and keeps the hair below the crown no wider than the head.
  - Without a shape, hair cards were about 0.7 mm wide relative to a 23 cm head and were invisible.

**Renderbench:**
- `apps/renderbench/VividHumans.h`, recipe `"vivid"`. Busts stand on a plinth (`base`) or at a head position. Figures walk a closed Catmull-Rom loop with stops: rest-to-rest legs, 0.5 s blends, and a turn by `lookYawDegrees` while standing. Each frame:
  - idle face → FaceController → rig compose plus the CPU morph stream
  - the groom card model rigidly follows the head
  - everything is a pure function of the bench clock.
- Streaming: `"cell"` follows that BenchStreaming cell.
  - When the cell starts loading, a worker builds the CPU assets.
  - The owner thread uploads them and draws them while the cell is resident.
  - When the cell unloads, they are released after the GPU fence.
  - Settled views build synchronously.
- Bench.h hooks: load, sync after the streaming update, draw next to `additions.draw` with the same clock, report `"vivid"`, release.
- CMake links `aiverse_vivid_human` when it exists and defines `AIVERSE_BENCH_VIVID`.

**Museum (tools/renderbench):**
- `run_room_module` also runs companion modules `museum_rooms/<hall>__<part>.py`. Any `"recipe"` key in a returned dict is merged into scene.json, and collisions are refused.
- `streamed_halls()` gives hall 6 its own cell `hall-range` (detail_range.gltf). The range module's draw-only props join it automatically.
- `museum_rooms/range__vivid.py`, which owns the front area u 0..12 (the range lane u 12..42 belongs to range.py):
  - **Busts:** four busts on 1.22 m stone plinths in an arc (radius 2.75 m around u 6.2, v -1.7) facing its centre. Eyes are at about 1.61 m above the floor.
    - Лена, 27: light skin, blue eyes, long red hair.
    - Кваме, 34: very dark skin, short curls.
    - Мэй, 45: medium skin, long black hair.
    - Иван, 71: wrinkles, grey-green eyes, short grey hair.
    - Each has an emissive plaque.
    - Expressions cycle on a 22–31 s period: Happy, Surprise, Sad or Angry, and a viseme phrase.
  - **Sign:** a Russian sign «VIVID · цифровые люди» on the wall behind them.
  - **Walkers:** two full-body walkers on an oval (centre u 6.6, v 2.7; axes 3.5 × 1.95 m), 1.15 m/s, half a period apart, with two stops per lap that turn ±70°.
  - **Cameras:** Hall6-VIVID-Portraits, Hall6-VIVID-Lena (close-up, fov 35) and Hall6-VIVID-Walkers.
- **Lights: 2 new point lights**, `range-vivid-key` and `range-vivid-rim`. The scene is now at **32 of 32**.
  - The key light (warm, above the arc centre) bakes a 64 px cube shadow; the rim light (cool, behind the busts) bakes 48 px.
  - The point-shadow atlas is at 4 124 192 of 4 194 304 texels.
  - **Any further light (e.g. from museum/range) exceeds 32: drop `range-vivid-rim` first.**

## Tests really run (Linux x86_64, gcc, Release, Ninja, build tree /home/claude/build-vivid; KINGSTON is not available here)
- `ctest -R '^vivid_human_(figure|appearance|rig|creator)$'`: 4/4 passed. human_appearance now expects 12 targets.
- After the groom change, `tests/vivid/human_figure.cpp` was rebuilt against the new HumanGroom.cpp and printed `vivid human figure PASS`. That run was a manual compile and link outside ninja; the full rebuild is reported below.
- `tools/renderbench/museum_showcase.py <out> --no-strata`: OK. It reports 32 lights, cells hall-materials/light/gi/glass/range, and `vivid.cell = hall-range`.
- `tools/renderbench/museum_check.py`: RESULT OK. Routes, steps, headroom and the oculus seam are unchanged with the new plinths.
- CPU check of the recipe humans, using `VividHumans::prepare` with the real clips (scratch program, not committed):
  - Bust eyes are 1.61 m above the hall floor.
  - Walker ankles are 0.05–0.14 m above the floor.
  - Over 60 s of walking, the stance foot slides 1.8 mm per frame on average at 60 fps, about 9 % of the walk speed. Most of it comes from path curvature and blends.
  - A position jump at a stop at 0 was found by this check and fixed in 255e43311.
- Geometry-only CPU previews (matplotlib, **not engine renders**) were sent to the coordinator under /mnt/user-data/outputs/vivid-preview/.
- `python3 tools/skills/catalog.py generate` and `python3 tools/skills/audit.py --strict`: 0 errors.
- `tools/vivid-creator/test_optical_ab.py`: 1 failure, `changed_per_channel [2000,2000,0]`. It also fails on the base commit 7a73ba8ec, so it is pre-existing and not caused by this branch.
- `aiverse_renderbench` compiled and linked at b96a7d455. The rebuild with b52084a08 and the full set of vivid test targets: see the final section.

## Not run / not verified
- No GPU anywhere:
  - Metal / Vulkan / GL rendering of the humans: skin SSS, eye refraction, hair cards, the CPU morph stream on a real device.
  - The streaming cell transitions with the humans.
  - Frame time.
- `tools/vivid-validate.sh`: it is macOS-only and switches the checkout to feature/vivid-digital-humans.
- Creator GUI captures; the Studio `studio_human_creator` test (it is not configured in this Linux tree).
- The merged-tree Mac quick gate. `tools/agents/evidence.py` reports were not recorded, so the manifest tests check stays not_run.
- Groom simulation: the cards are static, rigidly attached to the head.
- Walker collision with the visitor or each other: there is none. They share one loop, half a period apart.

## Known limits (honest)
- The VIVID humans in the repository are **procedural reference art**: ellipsoid heads, eyes and bodies. The look is a mannequin, not a scan.
  - The coordinator has asked for an investigation of a realistic licence-compatible source (Rocketbox, MIT). The plan was sent, and implementation is paused until confirmation.
- The figure's body parts are rigid, not skinned, so joints show gaps and overlaps in motion.
- Feet slide slightly on curves. While standing, the turn pivots the whole figure.

## What to check on the Mac
1. Run `cd demos/museum && ./run.command stills`. It regenerates the scene because the generator is newer and builds renderbench, which now links `aiverse_vivid_human`.
   - In the stderr log, expect `VIVID lena (bust): 12 facial targets, … cell hall-range` for 6 humans.
   - The `report.vivid` audit should list the same 6 humans.
2. Cameras `Hall6-VIVID-Portraits`, `Hall6-VIVID-Lena` and `Hall6-VIVID-Walkers` are the last three in scene.json `cameras`. On them, check:
   - Busts are at eye level and face the arc centre.
   - Skin differs (light / very dark / medium / aged).
   - The irises turn with the saccades, and the blinks close.
   - The hair is visible and does not cover the faces.
   - The plaques and the sign are readable.
   - Key and rim light read on the faces.
3. `./run.command walk`: enter hall 6 from the ramp landing at 1.125 m.
   - No pop-in at the door (streaming cell hall-range).
   - The two walkers loop, stop and turn, with their feet on the floor.
   - Expressions cycle on the busts.
4. If the range branch adds lights, regenerate and confirm 32 lights or fewer and that the atlas fits (renderbench errors out otherwise).
