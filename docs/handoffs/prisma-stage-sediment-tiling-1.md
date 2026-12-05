# PRISMA stage: sediment stochastic tiling — stage 1 (measure + shared kernel)

Branch `feature/sediment-tiling-dec05`, implementation commit `e955fab57cf81aaced3e99c18ff0a0b1e1984dad`
(parent `298f727360`, origin/main). Roadmap: PRISMA `sediment-stochastic-tiling` (in-progress).
Manifest: `docs/features/sediment-stochastic-tiling.json`.

## Finding

The MACRO model sediment sampler (PR276, `engine/render/MacroSedimentSampling.h`) already breaks the
tile period on MACRO mesh materials. Ground textures on the two terrain renderers did not:

- TerraWeave clipmap PBR (`terrainControlSampleMaterial`, `terrainVirtualMaterial`): the 4-tile detile
  blends four rotated/shifted copies whose weights change only over 4 tiles, so the shaded ground is
  still locally periodic with the tile. Prototype measurement of the one-tile-lag correlation: ~.89
  (plain repeat 1.0).
- Game terrain splat layers (`GameTerrainShaders.h`): plain repeat; the High-tier 35 % rotated overlay
  only touches albedo.

## Change

- `engine/render/StochasticTileSampling.h`: one kernel (C++ reference, GLSL, MSL). Sub-tile triangle
  lattice `grid = (1.75u - v, 2v)` (sites .57 tile apart, 60.2 degrees), per-site quarter turn + phase
  from an integer hash, squared barycentric weights, contrast restored around the coarsest-mip mean
  (gain fades to 1 between 1/32 and 1/8 tile per pixel). A 4-tile integer patch maps to the integer
  lattice offset `(7x-4y, 8y)`, so sites stay exact far from the render origin.
- TerraWeave: `TerrainMaterialSlot::stochasticTiling` -> `TerrainControlResolvedPalette::stochasticMask`
  -> U2 `flags.z` (was reserved). Colour/AO/normal/roughness use the lattice; height keeps the
  legacy taps so relief tracing, displacement, GI packets and CPU terrain queries are unchanged.
  Cells with `noDetile` keep the plain repeat. VT feedback requests the stochastic colour/normal pages.
- Game terrain: `terrain.layers[i].stochastic` (game.json / rules.json), mask in TU0 `pbr.z`, High tier
  only; Medium/Low (mobile defaults, A05s) are byte-for-byte the old fetch pattern.
- MCP `terrain_layer_tiling {layer, stochastic}` (set_manifest / rules_set, undoable); Studio terrain
  tool panel allowlist; skill `aiverse-terrain`; `docs/game-format.md`.

Cost per stochastic channel: 3 taps + 1 coarsest-mip read (legacy detile: 4 taps).

## Tests

Added: `stochastic_tile` (CPU, deterministic metric at 1/96, 1/24, 1/8 tile per pixel for plain,
legacy and stochastic; anchoring; seam continuity; shader text parity and wiring),
`stochastic_tile_glsl` (glslang ES 3.00/3.30: clipmap direct/VT/feedback, game terrain tiers),
`stochastic_tile_metal_compile` (MSL twins), `stochastic_tile_frame` (Metal: production
`terrainControlSampleMaterial` in plain/legacy/stochastic, reprojected one-tile-lag metric in
near/mid/far bands, PNG + CSV), extended `terrain_control_map` (mask).

Run here: syntax-only compile of `stochastic_tile_test.cpp`, `stochastic_tile_frame.cpp`,
`terrain_control_map_test.cpp`, `GameTerrainLook.cpp`, `TerrainDetailOps.cpp` (no errors);
`check_feature.py` (0 errors), `catalog.py check` (311 skills), `check_layers.py` OK,
`check_contracts.py` 0 errors. `tests/feature_gate_test.py` has 2 MCP-audit failures that are
identical on origin/main without this change.

NOT RUN: every build and every test above. Mac job `77-sediment-tiling-stage1.sh` is queued.

## Next

Collect the Mac log/captures, fix any compile issue, record evidence and real before/after Metal
captures, then measure GPU cost and update the manifest.
