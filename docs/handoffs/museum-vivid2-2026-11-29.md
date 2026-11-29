# Museum hall 6: VIVID MetaHumans, round 4 — handoff 2026-11-29

Branch `museum/vivid2` (worktree `/home/claude/wt-vivid2`, build tree `/home/claude/build-vivid2`, Linux x86_64,
gcc 13, Release, Ninja). Started from origin/feature/material-showcase-20261129 (e2d597342) and fast-forwarded
to the local integration branch 5cfe310d3, which already contains the previous VIVID round 3 (efcbb5704:
body-under-clothing cull, specular AA) and the SSR work. Area rules: AGENTS.md, docs/agents/motionweave.md,
engine/character/vivid/AGENTS.md, docs/agents/contracts/render-contract.md.

User verdict on the Metal build that this round answers: people fall apart; walk must be real captured
motion; clothing renders as triangles; flat plastic irises; white dots on garments; cloth too glossy;
unnatural hair.

## Commits
| SHA | What |
|---|---|
| c2f262d0b | MotionWeave `retargetBvhWalkCycle`, VIVID `humanMocapWalk`, museum mocap fetch + credits, Cloth shading model, hair lobes and procedural strand coverage, rim off for VIVID, adapter roles (MID_* cloth, baked eyes, opaque hair atlases, card tangents), iris detail fix, tests `motionweave_bvh_walk_cycle`, `vivid_metahuman_gpu_limits`, adapter cases |
| f6a25d08b | Face/partial skeletons follow the reference rig in world space (Taro's face skeleton has a different pelvis bind: the head separated from the body while walking); eye wet glints from every light; hair highlight defaults |
| (this commit) | Handoff |

## Per item

### 1. "People fell apart"
- **Found and fixed (all backends):** MetaHuman packages carry several skeletons (body, outfit pieces, face).
  Taro's and Ada's face skeleton has a *different* pelvis bind (Taro: 0.871 m vs 0.914 m). Walk keys were
  copied by joint name only where binds were identical, so the face skeleton did not follow: at mid-stride
  the head of the face mesh was 4 cm away from the body's head (measured: body head y 1.519, face head
  y 1.556, z 0.482 vs 0.434). Now every non-reference skeleton follows the reference rig in world space
  (`world = referenceWorld * referenceBind^-1 * ownBind`), per key. Measured after the fix (CPU, real
  packages, all same-name head/neck joints): 0.0 mm separation for ada, bo, bruce, taro.
- **Metal-specific limits checked in code** (no Metal here): joint palettes are split per draw to
  `kMaxPaletteJoints` = 80 (3 × float4 each → 3840 B, under Metal's 4096 B `setVertexBytes` limit and the
  GLSL std140 U3 block); per-vertex joint slots are 8-bit and always < palette size; vertex/index data are
  32-bit; the morph texture is 2048 wide and capped at 2^24 texels (8192 rows < 16384); MSL and GLSL
  skinning code read the same layout (`uchar4` joints / `UByte4N` weights). New test
  `tests/vivid/metahuman_gpu_limits.cpp`: a 900-joint skin, 72 000 vertices, 24 000 triangles with three
  scattered joints each → 3000 split primitives, palette max 72/80, every slot valid, skinning through the
  split palettes equals skinning with the source joints (error 0), plus static_asserts for the Metal limits.
- **Not verified:** a Metal run. If parts still separate on Metal after this round, capture with the Metal
  frame debugger which primitive is wrong (the palette path is now covered by the test above).

### 2. Walk: real motion capture
- Source: CMU Graphics Lab Motion Capture Database, MotionBuilder-friendly BVH conversion (B. Hahne),
  GitHub mirror https://github.com/una-dinosauria/cmu-mocap. Trials 16_15 (Bruce) and 02_01 (Taro), 35_01
  spare. Licence: "free for use in research projects. You may include this data in commercially-sold
  products, but you may not resell this data directly, even in converted form" — not public domain, so the
  BVH files are **not committed**: `tools/renderbench/museum_mocap.py` downloads (or copies from
  `demos/museum/assets-incoming/mocap/`, gitignored) into `$OUT/mocap`, checks pinned SHA-256, writes
  `index.json`; run.command exports `AIVERSE_MUSEUM_MOCAP`. The hall 6 sign credits
  "mocap.cs.cmu.edu (CMU, NSF EIA-0196217)" (CMU's requested acknowledgement).
- Retarget (generic, reuses the existing MotionWeave BVH module and `solveTwoBoneIK`):
  `engine/render/BvhWalkCycle.h` `retargetBvhWalkCycle` — rest-pose alignment (T-pose source → A-pose
  target), gait-cycle extraction with loop closure, straight root motion at the cycle's mean speed (residual
  on the pelvis), per-frame ground contact, stance-foot lock with two-bone IK. The library
  `HumanoidRetargeter` was not used: it assumes matching rest poses.
  VIVID `humanMocapWalk` maps MotionBuilder → UE/MetaHuman names (pelvis, spine_01/03/05, neck_01/02, head,
  clavicles, arms, hands, legs, feet, balls) and handles the multi-skeleton packages (item 1).
- Host: renderbench path `"mocap": <bvh>`; clip phase = distance walked / stride, so planted feet stay
  planted on straight path sections (curves and the 0.5 s start/stop ramps still slide slightly).
- Measured (CPU, real packages): Bruce + 16_15: cycle frames 177..319, 1.183 s, stride 1.439 m (natural
  1.22 m/s; path 1.2 m/s); Taro + 02_01: 1.108 s, stride 1.284 m. Planted-ankle drift after locking 0.0–0.6 mm.
  Gait plots (side view every 0.1 s, front view, foot z/y over 3.5 s):
  `gait-bruce-16_15.png`, `gait-taro-02_01.png` (outputs below): flat foot-z plateaus = no sliding, arms
  hang and swing (no raised T-pose arms).

### 3. Clothing renders as triangles
- Mesh data checked (`/home/claude/vivid2-scripts/cracks.py`, `meshstat.py`): Bruce's jacket has smooth
  vertex normals (only real seams split), no T-junctions, no unwelded cracks; Draco decode is not the cause.
- Cause found: the garments were shaded as glossy PBR (Bruce's `MID_*` outfit materials had no cloth role)
  with the round-3 specular AA, whose roughness widening comes from screen-space normal derivatives that are
  constant per triangle on a low-poly mesh — every triangle got its own highlight width. Fix: `MID_*`,
  jacket, hoodie, coat, trousers, shorts, skirt, dress, socks, boots, gloves, outfit, techwear are cloth;
  cloth uses the new Cloth shading model (item 6), whose GGX lobe is damped to 45 %, so per-triangle
  highlight changes no longer show. Before/after: `before2-torso-bruce.png` → `final-torso-bruce.png`.
- Not changed: the specular AA itself (other materials rely on it).

### 4. Eyes
- The iris detail term was `clamp(luminance × 10, 0.15, 2.2)`: every exported iris map saturated to one
  flat value (the flat orange disc). Now ×2 around mid grey; the iris structure and limbal ring show
  (Ada/Taro "cinematic" packages: `eyes-final.png` row 3 vs `eyes-before-after.png` row 1).
- Baked eye maps (Bruce, Bo: `MI_EyeL/R_Baked`, painted iris + sclera) now get VIVID's eye BRDF (corneal
  refraction offset of the iris, wet coat) over the painted map (`eyes.bakedIris`), iris radius measured
  from the map; eye roughness 0.1–0.12 and the eye branch now adds every light's reflection (`ds`, grid
  lights included) as wet glints — round 1 of this change had lost the glints.
- Honest: still no true iris parallax depth mesh, no caustics, sclera of the cinematic packages is a flat
  procedural tint (their sclera texture is not in the GLB). Far from Unreal's eye shader.

### 5. White dots
- Not cracks (item 3 analysis). The model shader's generic rim term `amb·ao·base·(1−n·v)^3·0.25` lights
  pixels at full strength where the normal-mapped normal turns away from the viewer (folds, collars,
  plackets, silhouettes) — on white garments that is a bright dot. The rim is now off for VIVID humans
  (shading 2..5); the cloth ambient sheen uses the interpolated normal. The previous round's test (roughness
  1, no normal map) could not remove the rim term, which matches its result.
- **Not reproduced here:** the dots are not visible in the llvmpipe captures before or after (they were in
  the user's Metal screenshot). Unverified on Metal.

### 6. Cloth too glossy
- New `ShadingModel::Cloth` (U2 uv1.y = 5), GLSL and MSL in step: Charlie sheen (Estevez–Kulla) with
  Ashikhmin visibility, ambient sheen at grazing angles, GGX F0 and the extra light-reflection term ×0.45.
  Look values `cloth.sheen` 0.55, `cloth.sheenRoughness` 0.55. `before2-torso-bruce.png` (glossy white
  chest) → `final-torso-bruce.png` (matte fabric).

### 7. Hair
- MetaHuman hair cards were shaded as plain PBR. Now `ShadingModel::Hair` with strand tangents from
  `orientMetaHumanCardTangents` (principal axis of every card, root → tip away from the head centre) and a
  Kajiya-Kay/Marschner-style pair (white R lobe shifted to the root, pigment-tinted TRT to the tip, faded on
  the unlit side), GGX ×0.25. Defaults `hair.shine` 0.3, `hair.shineWidth` 0.45.
- Bruce's and Bo's card atlases are opaque RGB (no coverage: the exporter left the attribute atlas out), so
  the cards were solid sheets. The adapter detects opaque hair atlases (`hair.strandCoverage`) and the
  shader cuts procedural strands across each card (object space, perpendicular to the strand tangent),
  alpha-tested. `bo-hair-before-after.png`.
- Honest: still alpha-tested cards (no alpha-to-coverage, no sorted blending, no deep shadow / self-shadow
  maps, no root-to-tip colour from data because the attribute channel meaning is not documented in the
  export). Highlights on the lit side are still slightly orange under the hall's light on llvmpipe.
  Bo/Bruce eyelash cards remain blocky (alpha-tested `LashMat` with a 0.33 cutoff).

## Tests really run (Linux, /home/claude/build-vivid2)
- At f6a25d08b: `ctest -R "vivid_|motionweave_bvh_walk_cycle|motionweave_walk_generator"`: 23 of 25 passed
  (motionweave_walk_generator, motionweave_bvh_walk_cycle and all 21 CPU vivid tests incl. the new
  vivid_metahuman_gpu_limits). vivid_vulkan_sculpt_id and vivid_gles_sculpt_id were not built (GPU
  sculpt tests, not configured in this tree): NOT RUN.
- `python3 tools/skills/catalog.py check`: 308 skills validated.
- Renderbench with the four real packages (Linux, xvfb, llvmpipe), 960×540, `--profile hdr`, cameras
  Hall6-VIVID-Portraits / -Closeup / -Walkers plus scratch face/torso cameras added to a scratch copy of
  scene.json (not committed); peak RSS 2.3–3.4 GB (GL), 4.35 GB (Vulkan). GL and **Vulkan lavapipe**
  (`AIVERSE_GFX=vulkan`, "Vulkan llvmpipe (LLVM 20.1.2) / 1.4.318") both render the new shaders; the
  Vulkan close-up matches GL (`vk-face-bruce.png`).
- "Before" images: the round-3 binary (/home/claude/build-vivid/aiverse_renderbench, efcbb5704) on the
  same scene.
- Captures are dark: the hall is lit low and auto exposure has only 3 warmup frames (30 warmup frames did
  not change it). Comparisons are like for like.

## Not run / not verified
- **Metal** (MSL compiled nowhere here): the MSL changes (Cloth, hair lobes, strand coverage, eye glints,
  rim) mirror GLSL line by line but are unverified; the white dots and "falling apart" on Metal are not
  reproduced here.
- The merged-tree Mac quick gate.
- Walk in motion on GPU: CPU gait analysis frame by frame plus 6 GPU frames of the walkers at t = 6.0..7.0 s
  (`walk-frames.png`, hdr, f6a25d08b binary); `--sequence` produced no files under xvfb (not investigated);
  no video.

## Images
/mnt/user-data/outputs/vivid2/ (not committed): before = round-3 binary efcbb5704, after = this branch.
before2-portraits / final2-portraits, before2-face-{bruce,ada,bo} / final2-face-{bruce,ada,bo},
before2-torso-bruce / final-torso-bruce, before-torso-bo / final-torso-bo, eyes-before-after, eyes-final,
bo-hair-before-after, noshine-cmp (hair lobes on/off), vk-face-bruce (Vulkan lavapipe), walk-frames,
gait-bruce-16_15, gait-taro-02_01, final-closeup. (final-* were rendered at c2f262d0b + the hair/eye
follow-ups uncommitted at the time; final2-* and walk-frames with f6a25d08b's code.)

## Next steps
1. Mac: `cd demos/museum && ./run.command stills`; the log must show `mocap: walk-16_15: ready` and
   `VIVID walker-a-bruce: mocap walk 16_15.bvh ...`. Check walkers for separation, eyes, garments, hair.
2. If the white dots persist on Metal: capture one frame in Xcode and inspect the dot pixel's draw.
3. Hair: alpha-to-coverage or OIT for cards, a strand shadow term; re-export Bo/Bruce with coverage atlases.
