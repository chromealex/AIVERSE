# Museum geometry, textures, roof, dark room, hall 6, room hooks — handoff 2026-11-29

Branch `museum/geometry` (worktree `/home/claude/wt-geometry`), based on `feature/material-showcase-20261129`
(37ca4e6d0). Generator-only work: no engine, renderbench or WalkHost changes.

## Commits
- `7a73ba8ec` architecture rewrite (`museum_arch.py`), textures (`museum_textures.py`), roof exit, dark room,
  hall 6, long hall 5, landscape, wear decals, switches, room hooks (`museum_rooms/`), run.command.
  Pushed early for the room agents.
- `26b334463` `museum_check.py`, ramp-foot floor cut, removed the duplicated hall towers, per-room light ids, softer decals, README.
- `7145d92e1` merge of `origin/main` (456400e38, game-ai-kit skills; no conflicts, no museum files touched).
- The handoff commit follows; its SHA is in `git log` (the message starts with "Museum geometry handoff").

## What changed, by complaint
1. **Floor seam and doorways (8aa6407a).** Hall floors started at u = 10.65, inside the drum, so they overlapped
   the ramp/atrium floor. Their ceilings also stuck out of the wall as a lens-shaped sliver (6173acc8).
   Every curved surface now samples one shared angle list (`museum_arch.ANGLES`: 240 per turn plus every
   door/landing/tower/stair/hole edge). The drum is 0.4 m thick (R 11.0 to 11.4). Each door is a clean portal
   (`portal()`): two planar jambs and a soffit in a dark steel-like `DoorFrame` material, plus a stone threshold
   whose curved edge shares vertices with the landing. Halls start at the drum's outer face (u = 11.4).
   The stone jamb and lintel boxes that pierced the wall are gone.
2. **Straight landings (ee6f157a).** The ramp is flat for ±0.2 rad (±2.2 m along the wall) around every door
   (`LANDINGS`). The flights between landings are eased (C1) and reach 12–14 % at the inner edge. The threshold
   is at landing height, so there are no wedges and no overlapping floors.
3. **Protruding slab and streaks (6173acc8).** The ceiling sliver is removed (see 1). The drum LED slots no longer
   pass through the ramp slab: `drum_led_spans()` cuts them between ramp passes, and they are draw-only now.
4. **Oculus rim (b2b05a20).** The roof underside had 96 segments and the rim 60, which left cracks. Now there is a
   watertight thick rim: an inner face from 15.0 to 16.45 m, a 0.3 m cap, and an outer parapet face. The rim
   shares vertices with the roof underside; the checker confirms 275 of 275 seam vertices match.
5. **Wear and texture quality (6903013e, plus 02ff2500 for the wall panels).**
   - Floor: clean polished concrete, 2048 px over a 4 m tile, world-planar UVs (seamless across floor, ramp and
     roof). Roughness is smooth in 0.17–0.32, so SSR no longer switches on and off in blocky patches; the old
     threshold pores (+0.3) crossed SSR's 0.4 cut.
   - Wear is now alpha decals in `detail.gltf`, placed where people walk (`wear_decals()`): every threshold on both
     sides, in front of each bench, at the stair foot and head, at the spawn, and a 1.6 m walking line up the ramp.
     Scratches are drawn supersampled, tapered and clustered, mostly along the walking direction; heel marks
     are soft.
   - Walls: `concrete_panels()` at 2048×1536 per 2.4×1.8 m tile (≈1.2 mm/px) for 30 cm viewing.
     - "ties": a regular 3×2 grid per panel of 12 mm deep cone tie holes, with a mortar plug, staining halo and
       short run-off.
     - "dark": flush plugged ties on the same grid.
     - "studs": domed chrome caps 60 mm in from each corner, with contact AO.
     - All three have 8 mm V-groove joints, real AO (ORM red, bound as `occlusionTexture`), a smoothed height
       field before the normal map, and no random scratches.
   - Light wear stays only on bench tops (45 clustered marks) and brushed steel. Metal ORMs are now 1024 px with
     a quarter of the scratches.
   - Note for the mirror agent: `wear_orm()` also feeds `worn_mirror_orm`; only the function changed, not the
     hall 4 call.
6. **Roof exit.** From the terrace (11.25 m), 24 risers of 0.173 m on 0.30 m treads continue the spiral
   (5.63π–5.86π) through a roof opening. The opening has an L-shaped 1.05 m upstand and all its edge faces
   closed. The roof deck at 15.4 m has a parapet on the drum (to 16.45 m) and around the oculus. There is a sign
   "Выход на крышу" at the stair foot and a sign "Крыша · Небо" on a stand on the roof, plus one stair light and
   cameras `RoofStair`, `Roof` and `Oculus`.

## Coordinator additions
- **Surroundings (3dc408f5):** `landscape.gltf` (draw-only, `bake: false`). It is a paved plaza (1.2 m slabs)
  out to 30 m, then meadow rings to 360 m whose height rises 22–36 m beyond 70 m. The horizon is land even with
  the walk's hardcoded zFar of 400 m. The meadow is tinted with vertex colours (COLOR_0, now written by
  `Scene.write`). Recipe `far` went from 200 to 450, and `fogDensity` 0.0016 with `fogColor` [0.74, 0.8, 0.88]
  gives about 3 % haze at 20 m and 44 % at 360 m. The renderbench recipe has no terrain key, and TerraWeave
  (`terra-ground.json`) only drives the atrium tree and grass export, so the landscape is a plain model.
- **Dark room (eye adaptation):** at ground level under the first turn, at 270°, where the ramp is 3.0 m above
  the floor.
  - Door 1.6×2.4 m, then a dog-leg corridor (3 m out, 3.2 m sideways), then an 8×7 m room 3.2 m high.
  - Inside: a stone plinth with a gold sphere, jade and walnut blocks, a 90-star emissive ceiling, a faint amber
    glow line, and two very dim lights. Sign "Тёмная комната / Адаптация глаза (автоэкспозиция)".
  - `postfx.effects` gets `autoExposure` with keyValue 0.18, EV range −2…+3.5, speedUp 0.9/s (into the dark,
    slow), speedDown 2.2/s (back to light), centerWeight 0.4 and highlightRejection 0.3. The parameters follow
    `PrismaData.cpp` and docs/prisma.md Stage 23/57.
  - **PRISMA meters only with `AIVERSE_PRISMA_AUTO_EXPOSURE=1`** (Prisma.cpp:2014). `run.command` now sets it
    for `walk` and `tour` only (`run_live`); stills keep the fixed exposure, so existing captures stay
    comparable.
  - Adaptation uses `1-exp(-speed*dt)` with real frame time and per-view history. From the code, walk mode
    renders one persistent view every frame, so it should adapt. Not run: needs a Mac check.
- **Smoother curves (4e62f9a1):** 240 samples per turn instead of 60. The kerb is a chamfered profile and the
  handrail a rounded 120×60 mm steel section, both with per-vertex smooth normals along the sweep. Glass, the
  LED line, drum faces and the oculus rim are also smooth-normalled.
  - Architecture is now 38.3 k triangles (was 6.8 k), all in walk collision and shadow casters; detail is
    23.3 k triangles.
  - **STRATA for the architecture: not adopted.** Walk collision is built from the primary model's opaque
    triangles (`Bench.h` `appendShadowGeometry(collision, *model)`). Baked point shadows and CPU dynamic GI also
    take only models with `bake` set. A glTF material cannot be made "collision-only or invisible" in
    renderbench, because `castShadow` is not read from glTF and a fully transparent material drops out of
    collision. So a STRATA visual copy plus a low-poly collision mesh would draw both and z-fight.
  - Doing it properly needs a renderbench option for a hidden collision/caster model; WalkHost and Bench are
    owned by other agents. STRATA would also add a cook step and memory for geometry that is only about 40 k
    triangles; it pays off above roughly 0.5 M.
- **Light switches:** a plate and rocker at 1.1 m on the drum face, 0.3 m from the opening on the −v side of
  every hall and the dark room (draw-only, in `detail.gltf`).
  - Data is in `scene.json` `walk.switches[]`:
    `{"id": <hall id>, "position": [x,y,z], "normal": [x,y,z] (into the atrium), "lights": [pointLights[].id],
    "emissive": [{"model": "museum.gltf"|"detail.gltf", "node": <node name>}], "on": true}`.
  - Each `pointLights[]` entry now has `"id": "<room>-<n>"` and `"room"`. Emissive nodes are the room's
    LED, neon, softbox, bulb, stars and glow nodes; node names may repeat, for example the five "Bulb" nodes, so
    match all of them. Room modules can add theirs with `ctx.add(..., emissive=True)`.
  - The walk agent (`museum/walkui`) should confirm these names. They were relayed in an intermediate message;
    if the walk agent wants different names, change `walk.switches` in `museum_showcase.py` (search
    "light switches").
- **Hall 5 long and hall 6 (shells only):**
  - Hall 5 is 38 m deep (u 0..38, 11 m wide, 4 m high, floor 9 m), with three column pairs under the overhang.
    Its sign reads "Зал 5 · STRATA и LOD".
  - Hall 6 opens off a new ramp landing at 90° (floor 1.125 m, toward +Z). It has a 12×12 m front area and a lane
    u 12..42, 6 m wide. A 1.05 m firing-line counter is at u 12.4–13.0 and a sloped 3.2 m backstop at
    u 39.5–42. Walls, counter and backstop are in `museum.gltf`, so they collide. Its sign reads
    "Зал 6 · Анимация и стрельбище".
  - Hook: `tools/renderbench/museum_rooms/<id>.py` `build(hall, ctx)`, with stubs `lod_gallery.py` and
    `range.py`. The API is in `museum_rooms/__init__.py` and `RoomContext`. Frames are published in
    `scene.json` `museum.halls[]` as
    `{id, title, thetaDegrees, origin, forward, right, up, yawDegrees, floorY, size{width,depth,height}, door{center,width,height}}`,
    plus `range{…}` and `strataFront`.
  - Ids: materials, light, gi, glass, lod_gallery, range, darkroom.
  - Limits for room agents:
    - The scene has 30 of 32 point lights.
    - Renderbench model entries have no rotation.
    - The dynamic GI volume covers x and z from −22 to 23 m, so most of the gallery and the range get no GI.
    - The sun shadow bounds follow `museum.gltf` (now about 75 m wide), so sun shadows are coarser than before.

## Checks really run (Linux container, Python 3.13, numpy, Pillow)
- `python3 tools/renderbench/museum_showcase.py /tmp/museum` (with STRATA) prints: architecture 38341
  triangles, detail 23274, lights 30, cameras 15, STRATA 1400962 triangles (generation takes about 2.5 min).
- `python3 tools/renderbench/museum_check.py /tmp/museum` printed **RESULT: OK**:
  - `museum.gltf`: 0 degenerate triangles; bounds [−22.25, −0.05, −20.25]..[49.65, 17.39, 53.65].
  - 0 coplanar overlapping floor cells and 0 ceiling cells (4 cm cells, 8 mm tolerance). Before the fixes the
    same check found ramp foot over atrium floor (827 cells) and the duplicated towers.
  - Autopilot route: max step 0.017 m, min headroom 3.2 m, ends at 2.25 m in hall 2.
  - Route to the roof: max step 0.173 m (stairs; step height is 0.35), min headroom 2.37 m, ends at 15.400 m.
  - Dark room route: flat, min headroom 2.4 m.
  - Oculus seam: 275 of 275 matched.
  - `detail.gltf` has 824 degenerate pole triangles from `material_showcase.sphere`. These existed before, are
    draw-only and are reported but not failed.
- A hook smoke test (RoomContext add, light, camera and model, and `run_room_module` on a stub and a missing
  module) behaved as expected.
- A Python software z-buffer preview (flat shading, geometry only) of Atrium, DarkRoom, Hall6-Range,
  Hall5-STRATA, Landing-Hall3, Door-Hall5, Roof and RoofStair showed:
  - clean doorways on flat landings;
  - stair and roof opening, hills on the horizon;
  - dark room, range lane and long gallery closed.
  It does not test materials or lighting.
- Texture crops checked by eye: tie holes, normals, AO, studs and decals.
- `bash -n demos/museum/run.command`.
- **Not run:** any engine render, Metal, Box3D walk, auto-exposure, the merged-tree Mac quick gate, other
  backends. There is no museum feature manifest; the base branch had none either.

## For the coordinator on the Mac
1. Run `./run.command stills`. It regenerates automatically because the generator is newer, and keeps
   `scene/terra` and `scene/strata/cooked`; the STRATA instances did not move.
2. There are now 15 cameras; indices 0–7 are unchanged (diag uses 0 and 5).
3. What to look at, by camera:
   - **Landing-Hall3** (11) and **Door-Hall5** (12): straight landing, reveals and threshold. No wedge, no
     sliver above the door, no white streaks (complaints 1–3).
   - **Oculus** (13), and Atrium (5) looking up: the rim seam has no bright pixels (complaint 4).
   - **Hall1-Materials** (0), **Atrium** (5), **Ramp** (7): floor without uniform scratches or blocky SSR
     patches; decals at thresholds and benches; panels with regular tie holes at close range (complaint 5).
   - **RoofStair** (10), **Roof** (9): stair, opening upstand, parapets, sky, landscape and haze (complaint 6
     and surroundings).
   - **DarkRoom** (8): dark by design with fixed exposure.
   - **Hall6-Range** (14) and **Hall5-STRATA** (4): the shells.
4. Run `./run.command walktest` (autopilot to hall 2; the last waypoint now stops before the pillar).
5. Interactive walk:
   - up to the roof and along the parapets;
   - into the dark room and back out, to confirm eye adaptation both ways. If it does not adapt, check that
     the report's `capturedPrismaEffects` lists autoExposure as active and that the run used `run_live`;
   - fly up to check exteriors and hall bottoms.
6. Watch blended decals for sorting or z-fighting at distance: they are lifted 4/8 mm and drawn without a depth
   offset.

## Next
- If the decals flicker on Metal, raise `DECAL_LIFT` or move wear into a second UV set; renderbench ignores
  `TEXCOORD_1` for material maps.
- The room agents fill `museum_rooms/lod_gallery.py` and `range.py`; the walk agent implements
  `walk.switches`.
