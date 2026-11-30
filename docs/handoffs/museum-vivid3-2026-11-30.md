# Museum hall 6: VIVID MetaHumans, round 5 — handoff 2026-11-30

Branch `museum/vivid2` (worktree `/home/claude/wt-vivid2`, build tree `/home/claude/build-vivid2`, Linux x86_64,
gcc 13, Release, Ninja). Continues round 4 (`docs/handoffs/museum-vivid2-2026-11-29.md`) and the stopped agent's
uncommitted work (reviewed: posture levelling, skin-weight repair, ray-enclosure cull — kept, reworked where noted).
User reports answered (real Metal run, `/tmp/review3`): Ada's neck hole, Bruce's jacket shredding and bent-knee
walk, heads craned up while walking.

## Commits
| SHA | What |
|---|---|
| 8e6833aac | Visibility-based body cull, seam-safe weight repair, runtime rig follow, posture levelling, upright CMU trials, tests |
| 5a0fca03c | Handoff |
| (this commit) | Handoff update: Ada/Bo walking, Vulkan still |

## 1. Ada's neck hole (body-under-clothing cull)
- Cause: round-3 cull hid every body/face-skin vertex within 3 cm behind a garment vertex — including the
  neck inside Ada's open collar (seen through the opening) and the face mesh's lower edge.
- Fix (`cullMetaHumanBodyUnderClothing`, generic): a covered vertex is hidden only if it is *enclosed*:
  of 200 hemisphere rays (cosine-weighted, as a viewer sees it) < 5 % (`visibleFraction`) escape the
  garments **and the skin itself** (hood openings do not count: the head is in the way) within 40 cm; the
  same must hold 2.5 cm up and down *along the surface* (margin below collar/neckline/cuff lines; face mesh
  never cut above a garment top edge). Small covered islands (≤ 48 triangles) not connected to uncovered
  skin are hidden as well (noise). The stopped agent's version (any escaping ray = visible, margin along
  world Y) kept almost everything: Taro's skin poked through the hoodie (`necks-stoppedagent-vs-round5.png`, top).
- Measured (CPU raster of the bind pose, 6 views, culled skin drawn red over garments; red visible = hole;
  `cull-*.png`): visible culled pixels HEAD → round 5: Ada 7886 → 67, Taro 5337 → 0, Bo 13121 → 0,
  Bruce 4709 → 0. Hidden triangles HEAD → round 5: Ada 10746 → 3348, Taro 6819 → 1733, Bo 4598 → 1658,
  Bruce 7848 → 2189. Cull time 0.5–0.9 s per package.
- GPU (GL llvmpipe, hdr, 1280×720, real packages): `new-neck-{ada,taro,bo,bruce}.png`, `new-neck34-*.png` —
  Ada's neck continuous into the open collar, no grey collar interior; Taro's hoodie without skin patches.
- Remaining: Ada 67 px (side/back of the collar, ≤ 36 px per view) still culled-visible at bind; Bo's T-shirt
  collar shows small dark marks before and after (not skin coloured — likely the collar's inner layer;
  not investigated).
- In motion (Ada and Bo walking the museum loop, tracking close-up, 14–15 frames each, GL):
  `walk-ada-bo-neck-round5.png`, `walk-ada-close-round5.png` — collar opening shows the neck, no hole.
- Vulkan lavapipe ("Vulkan llvmpipe (LLVM 20.1.2) / 1.4.318"): `vk-neck-ada.png` matches GL.

## 2. Bruce walking: jacket shreds, hunched gait
- Jacket: two causes. (a) Noisy exported skin weights (stopped agent's finding; ~1/3 of edges jump > 50 %).
  (b) Their repair was per primitive: the 80-joint palette split cuts the jacket into 23 primitives, so seam
  vertices got different weights and opened. Now `repairMetaHumanSkinWeights` works per mesh across all
  primitives (welded positions, sparse skin-joint weights, top-4 among joints every sharing primitive's
  palette can address). Seam gap under the walk (CPU, idle+walk+rig+follow, all materials): Bruce max 145 mm /
  1022 positions > 2 mm → 1.2 mm / 0; Bo 107 mm / 780 → 10.9 mm / 2; Ada, Taro clean (untouched, 0.1 mm).
- `HumanRigFollow` (VIVID, header): after every layer (idle, walk, morph joints, correctives) the outfit/face
  rigs follow the body rig in world space each frame (renderbench VividHumans). Guards against per-rig
  clips (the preview idle) separating rigs with different binds; on these packages it changed no measured
  stretch (follow had already been baked into the walk keys), so it is a guard, not the jacket fix.
- Posture: CMU 16_15 (Bruce's old trial) has ≥ 15° knee flexion in stance and 9–12° forward trunk lean
  after retarget. Walkers now take 07_01 (Bruce: stance knee 0°, swing 72°) and 35_01 (Taro); plus
  `BvhWalkCycle` posture levelling sets the cycle-mean trunk lean to 3°. Bruce chest lean +0.1..+5.9°
  (was +8.6..+12.1°). Pelvis dips 1.4–7.4 cm over the cycle (normal vertical excursion).
- Images: `walk-bruce-before-round4.png` (shreds), `walk-bruce-close-stoppedagent.png` → `walk-bruce-close-round5.png`,
  `walk-bruce-side-round5.png`, zoom `walk-bruce-zoom-stoppedagent-vs-round5.png`.
- Remaining: the ragged yellow/black boundary under the arms is in the jacket's colour/region mask (also
  visible standing in round 4 `final-torso-bruce.png`), not geometry. Not changed.

## 3. Head craned up while walking
- `retargetBvhWalkCycle` maps rotations as deltas from the source rest frame; CMU rest frames carry the
  performer's T-pose head/trunk carriage, so the target looked up. New options `trunkBase/trunkTop/neckBase/head`:
  constant world tilt about the lateral axis (trunk to 3°, then cycle-mean head pitch to 0° spread over the
  neck chain); per-frame nod/bob kept. `meanRelative` (clavicles) removes the T-pose shoulder offset.
- Measured over one full cycle with the renderbench layer order (idle → walk → rig → follow), 64 samples,
  head forward vs bind (+ = up): **Bruce + 07_01 −2.2..+2.7° (mean +0.4)**, **Taro + 35_01 −0.9..+2.0°
  (mean +0.7)**. Before (HEAD c83794ed3 code, same tool): Bruce + 16_15 +12.1..+17.0°, Taro + 02_01
  +29.7..+36.7°. CSV: `headpitch-csv/`. Side views: `walk-bruce-side-round5.png`, `walk-taro-close-round5.png`.

## Tests really run (Linux, /home/claude/build-vivid2, at 8e6833aac's tree)
- `xvfb-run ctest -R "vivid_|motionweave"`: **40/40 passed** (incl. vivid_vulkan_sculpt_id, vivid_gles_sculpt_id,
  all motionweave_*). New cases: `motionweave_bvh_walk_cycle` levelling (capture leaning 14°, looking up 11° →
  gaze −0.0..−0.0°, lean 3.0°, stride unchanged); `vivid_metahuman_adapter`: tube torso + open-collar shirt
  (enclosed skin hidden, neck above collar and a margin ring kept, exposed skin and garment untouched),
  noisy weights over two palette-split primitives (seam weights equal, no new joints), rig follow.
- Renderbench, real packages, GL llvmpipe under xvfb, hdr: portraits/neck stills and tracking video tours
  (scratch scenes, not committed); one Vulkan lavapipe still (Ada neck).

## Not run / not verified
- Metal / the merged-tree Mac quick gate.
- Vulkan walking frames (only the standing neck still ran on Vulkan).
- Merge of origin/feature/material-showcase-20261129 (still at 07efc9c76, the RT merge has not landed yet).

## Images
`/mnt/user-data/outputs/vivid3/` (not committed).
