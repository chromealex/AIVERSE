# AIVERSE museum — walkable engine demo

A round concrete atrium open to the sky through an oculus. A spiral ramp with a glass railing
climbs 2.5 turns (11.25 m) along the wall; one themed hall branches off it every half turn, and a
sign beside every door says what the hall shows. In the middle stands a TerraWeave oak on a bed of
TerraWeave meadow grass, lit by the sun through the oculus with volumetric shafts.

| Where | Height | What it shows |
|---|---|---|
| Atrium | 0 m | volumetric light, TerraWeave Arbor oak and meadow grass, dynamic GI, physical sky |
| Hall 1 | 0 m | PBR materials: chrome, gold, brushed copper, lacquer, ceramic, walnut, steel, glass, emissive |
| Hall 2 | 2.25 m | coloured point lights with baked shadows, neon strips |
| Hall 3 | 4.5 m | dynamic GI: Cornell box, colour bleeding from the red and green walls |
| Hall 4 | 6.75 m | glass and reflections: tinted glass on a mirror floor, mirror wall, chrome, SSR |
| Hall 5 | 9 m | STRATA virtual geometry: three sculptures, 1.4 M triangles (GeometryScene, STRATA on) |
| Terrace | 11.25 m | view down into the atrium |

Architecture: cast-concrete panels in three styles (light with tie holes, dark charcoal, trowelled
with chrome studs), linear LED slots in walls and ceilings, a light line under the handrail, worn
surfaces (scratched floor and metals, chipped concrete, dented wood).

## Walk

Double-click `run.command` (macOS, Metal). The first run configures a KINGSTON build with
`-DAIVERSE_BUILD_RENDERBENCH=ON -DAIVERSE_ENABLE_PHYSICS=ON`, builds `aiverse_renderbench` and
`aiverse_terraweave_vegetation`, exports the tree and grass, cooks the STRATA hierarchy once
(several minutes; later loads take under a second), renders the stills and opens the museum.

Controls: click the window to capture the mouse · WASD walk · Shift run · Space jump ·
F fly (E / Q up and down, F again to land) · Esc releases the mouse, Esc again quits.

Modes (`./run.command <mode>` or a `.mode` file): `walk`, `stills`, `tour`, `walktest`
(autopilot up the ramp into hall 2, reports the final position), `diag` (16-frame temporal noise).

## Shooting range (hall 6)

The lane behind the firing-line counter of hall 6 (u 12..42) is a working range. Three weapons lie on
rubber mats on the counter: the Springfield XD sub-compact (first-person arms rig), a T77 and an AKM
(display only). At the counter: **E** picks up the pistol (E again puts it back; walking away from
the counter returns it), **left click** fires, **R** reloads (10-round magazine, 60 in reserve).
Six steel plates at 20, 28 and 36 m react to where they are hit: the upper face knocks a plate down
(it stands up again after 3 s), an outer edge spins it on its post, a low hit makes it wobble. Holes
stay on the plates and the backstop, sparks and dust fly, the scoreboard over the lane counts
score, hits, shots and rounds left.

- Logic: shared ECS library `engine/mechanics/EcsReactiveTargets.h` (`ecs-reactive-targets`, skill
  `aiverse-ecs-reactive-targets`) over the shared hitscan resolution, ammo/reload and cadence
  components, in a 60 Hz `Simulation`; host `apps/renderbench/WalkRange.h` (one `WalkHost::interact`
  hook). Shots fire only with the pistol in hand inside the firing zone: the rest of the museum stays
  a walk. Walls and the backstop stop shots through the Box3D walk collision.
- Presentation: `render::Animator` plays the GLB's idle/walk/fire/reload clips; SpectraFX
  `ParticleSystem` muzzle flash, sparks and dust; `render::ImpactMarkBuffer` holes; procedural synth
  sounds through the engine `AudioEngine`; camera-attached crosshair and hit marker (red: knock-down).
- Content: `tools/renderbench/museum_rooms/range.py` (posts, mats, key plaque, scoreboard frame,
  credits sign, one light; data in `scene.json museum.halls[range].data.range`).
- Weapon models are third-party, CC BY 4.0, not in this repository: put
  `fps_pistol_animations.glb`, `t77_handgun.glb` and `akm.glb` into `demos/museum/assets-incoming/`
  (gitignored; package draft and full attribution in `packages/museum-range-weapons/`). A missing
  file only disables that weapon (stderr says which).

Credits: "FPS pistol animations" by Cransh (arms "FP Arms" by bumstrum, pistol "Springfield Armory XD
Mod.2 Sub-Compact" by raimeiyonke), "T77 Handgun" by 4d_Bob, "AKM" by suspensy — all CC BY 4.0,
sketchfab.com.

## How it is built

- `tools/renderbench/museum_showcase.py` writes everything procedural: architecture (`museum.gltf`,
  ~6.8 k triangles: collision mesh and shadow casters), high-poly props and glass (`detail.gltf`),
  STRATA sculptures (`strata/*.gltf` + `strata.json`), signs (text in Inter from `third_party/fonts`),
  PBR textures with wear, the renderbench recipe, a camera tour, the TerraWeave ground snapshot.
- `run.command` exports `aiverse_terraweave_vegetation --catalog botanical` (oak scaled 0.58 to fit
  inside the ramp, nine meadow grass patches) and puts them into `scene.json`.
- renderbench gained `--walk` (`apps/renderbench/WalkHost.h`): the engine's kinematic capsule
  `physics::stepCharacter` on a static Box3D mesh of the opaque architecture plus
  `render::CameraLook`; the window renders at the display's real pixel size. Recipes also accept
  `"geometryScene"` (GeometryScene with STRATA/HLOD) and per-model `"scale"`.
- Lighting: point lights in the static light grid with baked cube shadows (≤ 32 lights) instead of
  Luma. Luma's screen-space light buffer is capped at 32–64 k pixels (1/8 of 1080p), which looked
  pixelated and shimmered while moving; the grid is per-pixel at full resolution.

## Verified

Mac Studio M3 Ultra, Metal, `--profile full`: eight stills complete; frozen-camera temporal noise
0.61 (hall 1) and 1.52 (atrium, mostly foliage) mean RGB8 difference between frames; the autopilot
walked from the spawn around the sign and planter, up the ramp and into hall 2 (feet at 2.245 m,
22 of 23 waypoints; the last one is behind a pillar, which correctly blocked it).

## Limits

- Collision covers the opaque architecture only: props, the tree, glass panels and STRATA sculptures
  can be walked through (the railing kerb and handrail are solid).
- Dynamic GI runs on the CPU backend (the GPU path fails on publication here).
- Glass is alpha-blended (no refraction). Point-light shadows are baked cube maps (128 px).
- Luma is not used: its screen buffer resolution is too low for close-up hero lighting.
- Windows/Vulkan, Web and mobile are not checked; no HUD — the signs are the guide.
