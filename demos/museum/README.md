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
| Hall 4 | 6.75 m | glass and reflections: tinted glass on a mirror floor (SSR), a true planar mirror on the back wall, chrome |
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
- The mirror on the back wall of hall 4 is the engine's planar mirror (recipe `"planarMirrors"`,
  `engine/render/PlanarMirror.h`): the hall is drawn once more from the camera reflected in the
  mirror plane (clipped at the plane) into a 3/4-resolution target, only while the mirror is in view
  and within 16 m; otherwise the polished panel behind it shows. Camera 8 `Hall4-Mirror` looks at it.
  `run.command` regenerates the scene when the generator is newer than `scene/scene.json`.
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
- Glass is alpha-blended (no refraction). The mirror does not show the PRISMA sky, particles or
  terrain/custom renderers (none in hall 4); one mirror is rendered per frame.
- Point-light shadows are baked cube maps (128 px).
- Luma is not used: its screen buffer resolution is too low for close-up hero lighting.
- Windows/Vulkan, Web and mobile are not checked; no HUD — the signs are the guide.
