# Museum trees: natural limbs, life cycle bar, trunk collision — handoff 2026-11-29

Branch `museum/trees` (base `feature/material-showcase-20261129` 37ca4e6d0), worktree `/home/claude/wt-trees`.

## Owner feedback addressed
1. Straight limbs: shared Arbor generator (every project, NO GENRE SPLIT), not museum code.
2. Bottom control showing growth and death of the tree, driven by the engine's age model.
3. The walker must not pass through the tree.

## Earlier fixes searched
`git log --all -- engine/world/TerraWeaveArbor*.h TerraWeaveTreePresets.h TerraWeaveModelAdapter.h` and every
remote branch (`origin/agent-terra-next`, `origin/feature/terraweave*`, integration/backup branches, `origin/main`):
no Arbor branch-shape commit is missing from this branch. The fixes the owner remembers are already here
(22c2bc898 "share organic branch curves", e4ae117a3 collar normals, 41a79fcff crown volume, 2026-11-21) — they
only added ONE shoulder bend near each limb's base and left twigs as single straight segments, with
shoulder ring spacing (t = step²) that put ~30% of a limb into its last straight segment: 4-5 m poles on the
oak (see `docs/evidence/museum-trees-20261129/oak-limbs-legacy-vs-natural.png`). Stage 159 (df80da6aa, World
Processes planet fall capsules) is on other branches only and is a different (planet) collision path.

## Changes
Commits: fa52e1fb1 (engine + tests), cbad4f715 (museum walk), this handoff (see `git log`).
- `engine/world/TerraWeaveArborMesh.h`: `ArborMeshSettings::limbCurvaturePermille` (0 = legacy, byte-identical
  curves) — natural broadleaf limbs: uniform growth nodes every ~1.1 m (6..12 rings), seeded random-walk kink
  of 4–12° at EVERY node, gravitropic belly with upturned tip, 2–4-node curved twigs, gentle trunk sway
  above the crown base (root flare stays vertical). Presentation curve only: the integer skeleton, seeds and
  saves are unchanged; children, sprays, wind pivots and colliders sample the same `curveSample`.
  `ArborMeshSettings::deadwoodPermille` applies `senescentTree` before meshing.
- `engine/world/TerraWeaveArbor.h`: `senescentTree(skeleton, deadwood)` — twigs shed, limbs break into blunt
  stubs, the trunk snaps into a snag; branch indices stay stable (removed wood = zero-length slot).
- `engine/world/TerraWeaveTreePresets.h`: `treeProfileAtGrowth(preset, env, seed)` (monotonic per-seed height,
  3+ limbs and no fine orders while young; mature = `treeProfileAtAge`), `treeCanopyAtGrowth`,
  `treeDeadwoodAtAge` (0 until 85% of lifespan, 1000 at 125%).
- `engine/world/TerraWeaveBotanicalAppearance.h`: botanical broadleaf gets curvature (oak/maple/willow/apple
  850, birch 600, poplar 350) and `curveSegments = 6`. Exported oak: 13 244 / 10 134 / 5 608 triangles (LOD0-2).
- `engine/world/TerraWeaveTreeLimbColliders.h` (new): capsules along the visible trunk/limb centrelines
  (deadwood aware, min radius, max height, budget); `TerraWeaveTreeCollidersBox3D.h`: `makeTreeLimbBox3DBody`
  (oriented static capsule).
- `apps/renderbench/WalkTree.h` (new): the life cycle and the bar (details below).
- `apps/renderbench/WalkHost.h` (+16 lines), `Bench.h` (+4 lines), `demos/museum/run.command` (writes
  `walk.tree` from the exporter catalog + `walk.font` = `engine/assets/fonts/ui.ttf`), `README.md`.
- Docs: `skills/world/aiverse-terra-vegetation/SKILL.md`, `docs/agents/terraweave.md`.

## Life cycle: real time or pre-generated?
Measured: all 28 age steps (makeArborModel + upload, textures borrowed from the exported tree) take
335–588 ms on the loaded Linux box (llvmpipe, 5 agents compiling). One step ≈ 15–20 ms, too long for a
per-frame regeneration while dragging, and releasing a model whose buffers may still be in flight is unsafe
on Metal. So: **pre-generated steps, swapped** (no GPU allocation/retirement after start). Playback (G) runs
the engine age clock at 25 ticks/s and shows the nearest step. Age model: matureTicks 100, lifespanTicks 400,
range ~4..500 ticks: stages Росток 6, Саженец 25, Молодое 55, Зрелое 100, Старое 320, Увядание 380,
Отмирание 440, Сухостой 500. Senescent leaves turn yellow-brown, dead bark greys (material tint per step).
Live forests are unchanged (ForestEcology / `setDeadTrees`); do not set deadwood on live ArborForestAdapter
prototypes (their wind pivots use the living skeleton).

## Hook for joining with the walkui bar (museum/walkui)
`WalkHost` owns `WalkTree tree; WalkBar bar;` and three calls from Bench:
- `walk.attach(d, config["walk"], additions)` right after `walk.initialize(...)` (inits the ImGui bar with
  `walk.font`, then `tree.initialize(d, walk.tree, additions, world.get())`).
- `walk.overlay(width, height)` right before `d.endPass()` in `Bench::draw` (UI pass left open by
  `resolvePrisma`): `bar.draw(w, h, [&]{ tree.drawControls(); })`.
- `walk.release(d)` before `additions.release(d)` in the shutdown.
Inside `WalkHost::event`: `if(bar.event(e)||tree.event(e))return;` (bar takes the mouse only while it is
released; tree keys G and [ ]). Inside `WalkHost::update`: `tree.update(dt);`.
To merge with a time-of-day bar: keep ONE `WalkBar` (or the walkui equivalent ImGui layer) and call
`tree.drawControls()` inside its window next to the time buttons — `drawControls()` only emits ImGui widgets
(status line, Play/stage buttons, full-width age slider). Other API: `tree.stages()`, `tree.minAge()/maxAge()`,
`tree.setAge(ticks)`, `tree.report()` (Bench writes it to `report.walk.tree`).
Env for captures: `AIVERSE_WALK_TREE_AGE=<ticks>`, `AIVERSE_WALK_TREE_PLAY=1`.

## Tests really run (Linux, gcc, `/home/claude/build-trees`, Release, `-DAIVERSE_BUILD_RENDERBENCH=ON -DAIVERSE_ENABLE_PHYSICS=ON`)
- Built: `aiverse_terraweave_arbor_test`, `aiverse_terraweave_model_test`, `aiverse_terraweave_vegetation`,
  `aiverse_terraweave_tree_lifecycle_test`, `aiverse_terraweave_tree_lifecycle_physics_test`, `aiverse_renderbench`.
- `aiverse_terraweave_arbor_test` exit 0; `aiverse_terraweave_model_test` exit 0 (existing botanical LOD/
  wind-pivot assertions with the new curves).
- `aiverse_terraweave_tree_lifecycle_test` exit 0: longest straight run (segments turning < 1.5°) oak 152 cm
  (legacy 501), maple 131 (426), birch 230 (410), willow 133 (394); mean node turn 9.7–13.9° (legacy 6.6–7.3°);
  children start on the parent's kinked curve; deterministic mesh; monotonic growth for 3 seeds; deadwood
  monotonic (oak 221 → 5 branches, trunk 1396 → 617 cm), no floating wood; capsules lie on the visible curve.
- `aiverse_terraweave_tree_lifecycle_physics_test` exit 0: every limb capsule is hit by a ray across its axis
  (rotation correct), and the engine kinematic character walking at the trunk (museum scale 0.58) keeps
  ≥ 0.57 m from the trunk axis (0.06 m without tree colliders) — it slides around, never through.
- Exporter: `--catalog botanical --variants 1 --seed 2718 --age-ticks 100 --mature-ticks 100` with dummy 8×8
  PBR maps: 10 trees + 9 grass patches, oak seed 548942851528931450.
- renderbench `--walk` on Xvfb + Mesa llvmpipe GL (museum scene without STRATA/dynamic GI, 480×270, profile
  low, autopilot one waypoint): complete true for ages 20, 100, 450; Cyrillic bar visible
  (`docs/evidence/museum-trees-20261129/linux-llvmpipe-walk-bar-ages-20-100-450.png`, dummy blue textures).
  The 960×540 `--profile full` run timed out on llvmpipe (not a failure signal, just CPU).
- Not run: Metal build/run, merged-tree Mac quick gate, full `aiverse_tests`, interactive mouse use of the bar.

## What to check on the Mac
1. Build as `run.command` does. Delete `demos/museum/scene/terra` once so the stills re-export the oak
   with natural limbs (walk mode regenerates the tree itself; the stills draw the exported gltf).
2. `./run.command walk`: limbs curve/kink, no long straight poles (compare the owner's screenshot);
   console prints `walk tree: 28 age steps ... in N ms`.
3. Press G: sprout → mature → yellowing → bare → broken limbs → snag; `[`/`]` step through stages; Esc and
   use the bar buttons/slider with the mouse (clicks on the bar must not capture the mouse).
4. Walk into the trunk at several ages: blocked/slides around; nothing invisible blocks where wood was shed.
5. `./run.command walktest`: the autopilot path should still reach hall 2 (low limbs never extend below
   2.4 m outside 0.6 m of the trunk at any age — checked numerically, not on Mac).
6. ImGui on Metal at Retina size: bar width ≤ 980 pt, font from `engine/assets/fonts/ui.ttf`.

## Limits / next
- Branch junction welding, dead-wood bark texture (only a grey tint) and fallen limbs on the ground are not done.
- Wind on the walk tree: renderbench draws it static (as before).
- Feature manifest / roadmap entries not created for this museum-branch stage (coordinator decides on merge).
