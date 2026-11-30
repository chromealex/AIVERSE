# Museum hall 6: VIVID MetaHuman shading (skin, hair, eyes, mouth, face idle) — handoff 2026-11-30

Branch `museum/vivid3` (worktree `/home/claude/wt-vivid3`, build `/home/claude/build-vivid3`, Linux x86_64,
gcc 13, Release, Ninja). Base origin/feature/material-showcase-20261129 (07efc9c76), then merged
integrate/museum-main-rt 9b8fbdf48 (origin/main 81a0cefe9), origin/main 9e27fbef3 (universal subsurface
block) and origin/museum/vivid2 c6b745580 (round 5 geometry: neck cull, seam-safe weights, rig follow, level
gaze). Manifest `docs/features/museum-vivid-shading.json`. Area rules: AGENTS.md, docs/agents/motionweave.md,
engine/character/vivid/AGENTS.md, docs/agents/contracts/render-contract.md, docs/subsurface.md.
Name differs from `museum-vivid3-2026-11-30.md`, which is the geometry agent's handoff on museum/vivid2.

## Commits (first parent)
| SHA | What |
|---|---|
| 750fe5da7 | WIP: hair fringes + lobes, eye, idle face (first cut, unbuilt; its own skin diffusion was replaced below) |
| 583638f49, 8f08bccbf | merges: museum-main-rt (main 81a0cefe9), origin/main 9e27fbef3 (subsurface block) |
| 4f37e2b56 | Skin scattering through the universal subsurface block; the parallel skin diffusion dropped |
| f06568290 | Alive idle face; test `vivid_human_hair_fringe` |
| 22e546182 | Wrap shading looks up the sun shadow past the terminator (fix: back-facing skin/hair were sun-lit through walls) |
| 533620841 | Mouth occlusion for imported teeth / gums / tongue |
| 0b8f543a8 | Distant procedural strands fade into the translucent fringe; mouth AO on direct light; depth shade 0.3 |
| d1f80c163 | Baked looks stay PBR; lash cards masked in the package step; test contracts; skill |
| e61cd17ef | merge origin/museum/vivid2 (VividHumans.h Package fields: both sides kept) |
| 3684183fd | eye AO / vein band retuned, handoff, manifest, vivid.md |
| (next) | handoff: final test run |

## Per item

### 1. Skin SSS — the engine's own block, MetaHuman path
- Found: MetaHuman skin went through `applyHumanAppearance`, which set **ShadingModel::Pbr with no
  scattering** (main's subsurface handoff lists the same: "imported human skin is PBR with no block").
- Now the `skin` role sets `ShadingModel::Skin` (VIVID dual specular, F0 0.028) and
  `Material::subsurface = scaledSubsurface(subsurfacePreset("skin"), skin.scatter)` in **volume** mode:
  the universal block of 9e27fbef3 (SubsurfaceShaders.h SUBSURFACE permutation) does wrap, backlight,
  per-pixel lamps and the static light grid, and sun transmission through thin parts with the sun shadow-map
  path (Beer-Lambert per channel). No screen-space pass, no history: no temporal noise. Applied only to
  materials with the skin role (mask = role).
- Profile in real units: red mean free path `skin.scatterMm` (default 1.2 mm = the preset), melanin shortens
  green (−35 %) and blue (−50 %), haemoglobin green (−30 %) / blue (−15 %); `skin.transmission` 0.012 m.
- My first cut had its own skin diffusion in ModelShaders.h; it was removed when the block landed (the
  coordinator's instruction) — the SUBSURFACE injection anchors are intact (checked by the new test).
- Fix found on the way (all VIVID wrap models): `sh` was 1.0 wherever N·L ≤ 0, so wrap / Kajiya terms lit
  back-facing skin and hair with the full sun through the museum roof (hard-edged orange patches over the
  faces, `dbg.png`). The shadow is now looked up for shading models 2..4.
- Skin specular: dual lobe (sharp oily lobe 15 % + wetness), the wet "plastic" sheen of round 4 is gone.

### 2. Hair
- Shading (`vividHair`, GLSL + MSL): Marschner R (white, shifted to the root), TRT (pigment, shifted to the
  tip, broad), TT (forward scattering when the light is behind the hair), Kajiya-Kay strand diffuse blended
  with a half-wrapped card normal; evaluated for the sun AND the dominant point / grid light (new
  `keyLight()` in LightShaders.h: radiance-weighted direction of the grid cell's lights with their cube
  shadows; the museum is lit by point lights, the old lobes only reacted to the sun). Isotropic Phong
  reflections of grid lights damped on hair (×0.35).
- Soft edges without noise: **card fringes** (`HumanHairFringe.h`). Every hair / brow / beard / lash card
  primitive gets a twin sharing its vertex and index span (no new geometry, morph texels aliased) with a
  blended `Material::coverageFringe` copy of its looked material: it draws only coverage below the cutoff,
  faded to 0 at the strand edge; the alpha-tested core keeps depth and order. Deterministic: no dither, no
  stochastic alpha, nothing for TAA to resolve. (No alpha-to-coverage: the renderer has no MSAA target.)
- Package texture facts (data, not names): MetaHuman **attribute atlases** (R = A coverage, G depth,
  B seed — Ada, Taro) now feed seed = B and a depth self-shadow (`hair.depthShade`); before, the graph read
  coverage as the root and depth as the seed. Taro's moustache, goatee and brows, nearly invisible before,
  now render (`cmp-face1.png`, `cmp-eyes1.png`).
- Opaque baked atlases (Bo, Bruce): procedural strands are band-limited by the pixel footprint and fade into
  the translucent fringe at distance (no sub-pixel strand aliasing, no solid sheets).
- Lashes: Bo's and Bruce's lash material is a 1×1 white image (solid cards = the black blocks under the
  lids). Procedural lashes in the MetaHuman lash-atlas layout (6 UV bands, strands along v, tapered, curled)
  + fringe: `cmp-eyes2.png` (blocks → fine lashes). Ada/Taro lashes use their coverage map + fringe.
- Not done: root-to-tip colour from data (no root channel in these atlases), deep shadow maps, true per-
  strand sorting (fringe layers of one groom blend in draw order).

### 3. Eyes
- Iris parallax: the existing corneal refraction offset now follows a dome (deepest at the pupil).
- Sclera: band-limited procedural vessels (iso-lines of polar noise, denser toward the corners), warm
  subsurface tint, eyeball occlusion toward lids and corners (UV radius from the iris centre).
- Wet cornea reflects the room (`env`: environment / probe band) instead of a sky/ground gradient.
- Caustic: light focused by the cornea brightens the iris on the side away from the sun / key light.
- Ada's stare: the round-4 museum cycle ran Happy / **Surprise** / Sad / Angry at 0.85 intensity
  (EyeWide 0.68 in Surprise) plus visemes; museum faces now use mild moods at 0.3 and a resting upper lid
  (`lidRest` 0.12): `eyezoom-ada.png` (lid now covers the top of the iris).
- Honest: at the hall's light level (llvmpipe captures) veins and caustics are hardly visible; no iris
  parallax mesh, no eye-occlusion shell (the export's eyeshell stays hidden), no tear meniscus.

### 4. Face animation
- `HumanIdleFace.h` (deterministic, function of time + seed, frame clock): natural blink schedule
  (2.2–6.4 s hashed intervals, ~15 % double, ~12 % partial, 75 ms close / 30 ms hold / 190 ms open),
  micro-saccades inside fixations, lids follow a downward gaze, relaxed lid rest, slow brow / smile / cheek /
  press drift and breathing on the jaw; `subtle` blends mild happy / sad moods additively in the Tracking
  layer (an Emotion-layer channel replaced the drift and stepped at the ramp start) and drops the silent
  "talk" cycle. Measured (test, 90 s at 60 fps): 20 blinks (13.3/min), min gap 0.37 s (double blink),
  eyeWide max 0, browInnerUp ≤ 0.26, largest frame-to-frame drift step 0.0038.
- Recipe keys `microMotion`, `lidRest`, `expressionIntensity`, `subtleExpressions`; hall 6 portraits use
  0.3 / subtle. Defaults keep the former idle for other hosts (test checks it).

### 5. Mouth (coordinator addition)
- `HumanMouth.h` `occludeHumanMouth`: teeth / gums / tongue get a baked cavity occlusion in COLOR_0 (alpha
  = ambient occlusion, RGB = sqrt for direct light), 0.55 at the incisors to 0.08 at 4.5 cm behind, ivory
  tint, roughness ≥ 0.45. Before: white teeth glowing through parted lips (`cmp-face1.png` Taro row).

## Flicker (d2 = |a−2b+c| per pixel on luma, counted where > 12 and > 1.5·|c−a|; 16 frames, hdr, GL llvmpipe)
| case | before (round 4 shading) | after | box |
|---|---|---|---|
| hair-taro static | 975 px (0.0347 %) | 117 px (0.0042 %) | hair 230,130–720,540 |
| hair-taro, camera yaw 0.002 rad/frame | 17 253 px (0.613 %) | 6 617 px (0.235 %) | same |
| face-bo static (lashes, brows, hair) | 648 px (0.0143 %) | 275 px (0.0061 %) | head 180,0–780,540 |
| face-bo, yaw 0.002 rad/frame | 32 600 px (0.719 %) | 3 087 px (0.068 %) | same |
| hair-bruce static | 782 px (0.0219 %) | 322 px (0.0090 %) | hair 180,100–760,540 |
Static = TAA / temporal noise only (time frozen); the moving cases are the honest number. Remaining moving
flicker is geometric aliasing of card edges and the background wall edges at sub-pixel motion.

## Tests really run (Linux, /home/claude/build-vivid3)
- Final run on the merged tree (e61cd17ef + eye retune 3684183fd, i.e. with museum/vivid2 round 5):
  `ctest -R "vivid_|subsurface|motionweave_bvh_walk_cycle" -E sculpt_id`: 26 tests, 25 passed;
  `subsurface_frame_vulkan` hit the 300 s ctest timeout on the loaded host (load average 11 on 2 cores) and
  passed when re-run alone (`ctest -R ^subsurface_frame_vulkan$ --timeout 1500`: Passed, 216.6 s).
  Earlier on this branch `vivid_human_appearance` and `vivid_human_wardrobe` failed (lashes forced to Mask in
  the look; baked looks left Skin/Hair) — fixed in d1f80c163. New `vivid_human_hair_fringe`: fringe twins (span, morph alias, idempotent),
  arming from the looked source, material hash, card-texture detection, skin → subsurface block (volume,
  mm → m, melanin), lashes, mouth AO, SUBSURFACE injection anchors on the edited shader, GLSL/MSL presence of
  every new term, alive idle (determinism, blink rate, lid rest, no eyeWide, smoothness, legacy idle kept).
- Changed contracts in `vivid_human_appearance`: hair lobe names / weights (R 0.16, TRT 0.07, TT 0.45).
- `python3 tools/msvc/check_string_limits.py .`: 0 oversized pieces. `tools/skills/catalog.py check`: OK.
- Renderbench, real packages (ada, bo, bruce, taro + mh_materials.json), xvfb, `--profile hdr`, 960×540,
  exposure compensation 3.5 (the hall is dark on llvmpipe), GL llvmpipe; Vulkan lavapipe close-ups
  `vk-face-bruce.png`, `vk-eyes-ada.png`. Peak RSS 2.2–5.2 GB (4 GB swap file in my dir, removed after).
- "Before" = renderbench of the geometry agent's tree at round-4 shading (build-vivid2 binary, 00:34). The
  "after" binary also contains origin/main 81a0cefe9 + 9e27fbef3, so whole-scene brightness differences in
  the portraits (figures and garments slightly darker) are not all from this branch; compare the close-ups.
- The before/after stills and flicker sequences were rendered before the museum/vivid2 merge (e61cd17ef);
  the merged tree was rebuilt, its tests run, and one close-up rendered (`m-eyes-ada.png`).

## Not run / not verified
- Metal: MSL edited line for line with GLSL (hair, fringe, eye, skin specular, keyLight) but not compiled.
- Mac quick gate; `tools/vivid-validate.sh`; GPU sculpt-id tests (not configured here).
- Performance on device: hair/eye pixels run an extra key-light loop; card fringes add one blended draw per
  card primitive (3–5 per MetaHuman).

## Gap list vs Unreal MetaHuman (honest)
- Skin: no screen-space / Burley diffusion of the irradiance (the block is a per-pixel wrap + transmission
  model), no per-channel normal blur, no cavity / micro-normal detail maps, no dual-lobe specular from the
  MetaHuman specular map, no wrinkle maps.
- Hair: cards, not strands; no deep opacity / self-shadow maps (only card depth + facing), no multiple
  scattering, no per-pixel strand sorting, root-to-tip colour not in the exported data, no hair occlusion on
  the scalp skin.
- Eyes: no eye-occlusion shell, no tear line / meniscus, no geometric iris depth, caustic and veins are
  procedural approximations, sclera texture absent from the cinematic exports.
- Face: no RigLogic / corrective blendshapes, idle is procedural (no performance capture), no wrinkle maps
  driven by expressions, no eyelid-follows-gaze rig beyond the blink channel.
- Mouth: occlusion is a baked depth ramp, not a lip-aperture term.

## Images (not committed): /mnt/user-data/outputs/vivid-shading/
cmp-face1.png (Ada, Taro), cmp-face2.png (Bo, Bruce), cmp-eyes*.png, eyezoom-ada.png, cmp-hair1.png,
cmp-hair2.png, cmp-port.png, dbg.png (the sun-through-roof patches and their cause), vk-*.png, seq/*.

## Next steps
1. Mac: `cd demos/museum && ./run.command stills`, hall 6 close-ups; check the MSL compile of the hair /
   eye / fringe code and the SUBSURFACE permutation on Skin.
2. If Metal shows fringe order artefacts inside a groom: sort fringe twins after their own core per node.
3. Skin: per-channel normal blur inside the subsurface block (owner: render/subsurface) rather than VIVID.
