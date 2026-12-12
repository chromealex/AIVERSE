# Agent rules: LIQUA volumetric liquids

Mandatory reading before changing `engine/fluid/` or anything that feeds it. Newest stage notes at the end.

## Ownership

- LIQUA owns particle liquids: water in vessels, jets, viscous lava, mud. Module `engine/fluid`, CMake target
  `aiverse_fluid` (`AIVERSE::fluid`), namespace `aiverse::fluid`. Roadmap: system `physics`, item
  `liqua-volumetric-liquids` (target 4.2.0). Feature manifest `docs/features/liqua-fluids.json`.
- NEREID keeps surface water (rivers, ocean, height-field buoyancy). LIQUA never re-implements it; liquid that
  reaches a NEREID body is handed over (drain), planned in stage F6.
- AETHER (gas) and GRANULAR (2D cellular solids) are separate mechanics. Do not merge them into LIQUA.
- Neighbour search is SPATIUM's (`engine/spatial/GpuNeighborGrid.h`: `gpuNeighborReference` on the CPU,
  `GpuNeighborGrid` on the GPU). Do not write a second neighbour grid and do not modify `engine/spatial` from this
  area without the SPATIUM owner.
- Engine code only: no `libraries/` includes, no genre terms.

## Solver contract

- Position Based Fluids in kernel units (length / h). Positions are relative to the container's low corner.
- Scalar is a template parameter (`BasicLiquaSolver<S>`); simulation uses `LiquaSolver` (`Real`). Hash with
  `bits()`; never `Fixed::raw`.
- Each substep: predict (gravity, clamp), neighbour lists on quantised points (`kLiquaGridScale` units per h,
  query radius `kLiquaGridRadius`, a superset of r < 1), `iterations` x (lambda, delta, apply), velocity, XSPH.
  Every pass is per particle and reads only the previous pass's buffers (Jacobi), so the GPU twin maps one pass to
  one dispatch.
- GPU twin rule: the twin must follow each pass's operation order exactly. In the deterministic mode results are
  compared bit for bit; in the float mode by tolerance per step (the flow is chaotic, so never compare long runs).

## Stages

Plan F0-F8: project file `liqua/plan.md` (shared folder) and the roadmap item. F0 roadmap + manifest, F1 CPU
solver, F2 GPU twin, F3 colliders and bodies, F4 materials and emitters, F5 ECS and persistence, F6 rendering and
NEREID hand-over, F7 Studio/MCP/skill/examples, F8 performance.

### F1 (2026-12-12) CPU reference solver

`engine/fluid/Liqua.h`, test `tests/fluid/liqua_test.cpp` (CTest `liqua_cpu`): kernels, parameter validation,
resting block, dam break, jet, determinism, Fixed and FloatReal. Known limit: no wall density contribution yet, so
fluid next to walls compresses (a resting block's mean height drops by about a quarter of a spacing); fixed in F3
with boundary terms.

### F2 (2026-12-12) GPU twin

`engine/fluid/GpuLiqua.h` (`GpuLiquaSolver`, six passes plus SPATIUM's neighbour grid) over the new shared shader
scalar `engine/compute/GpuReal.h` (support header, both numeric modes). Catalog row `fluid.liqua_substep`
(BitExact in the deterministic mode; the float mode is tolerance-checked, so switch CPU/GPU only at safe points
there). Fixture `tests/render/compute_gpu_liqua_fixture.h` in the compute GPU runners. Linux lavapipe (Vulkan) and
llvmpipe (GLES 3.1): fixed 504 particles x 40 substeps bit-identical; float one substep max error 8e-7 / 1e-4.
Metal and Android NOT RUN yet. Runners now compile `engine/core/Fixed.cpp`.

### F3 (2026-12-12) walls, static geometry, bodies, buoyancy

- Boundary density: `liquaBoundaryTable` (poly6 sum over a half-space of wall particles, first layer half a spacing
  past the surface, 17 samples) adds the density solids give to nearby particles; walls and SDF use it, so a resting
  block keeps its height (test: mean height 1.000 -> 0.989 kernel units, density 0.999).
- Static geometry: `BasicLiquaSdf` (world-unit grid, negative inside) via `setSdf`; trilinear distance and analytic
  gradient (`sampleSdf`), particles kept `particleRadius` outside. Test cup: no particle leaves the cavity or enters
  the solid.
- Bodies: up to `kLiquaMaxBodies` spheres / oriented boxes per substep (`setBodies`), collision projection in the
  apply pass, per-particle contact (first body touched), per-body reduction (`bodyPush`, `bodyTorquePush`,
  `bodyImpulse`, `bodyAngularImpulse`, world N*s). Buoyancy emerges from the contacts: a 400 kg/m^3 box floats at the
  surface, a 3000 kg/m^3 box sinks (one particle layer can stay under it).
- GPU twin: boundary, SDF, body collision and body reduction passes; deterministic run with the SDF bowl, a moving
  sphere and a tilted box is bit-identical (positions, velocities, body impulses) on Vulkan and GLES; float within
  tolerance. The physics engine bridge (Box3D bodies <-> LiquaBody, impulses back) is part of F5 (ECS host).

### F4 (2026-12-12) materials, emitters, drains

- `BasicLiquaMaterial` (up to `kLiquaMaxMaterials` = 8 in `params.materials`, index 0 default water) and
  `liquaPreset` (Water, Oil, Honey, Mud, Lava). Per-particle material index and temperature.
- Viscosity follows temperature (hot -> cold), walls are resting neighbours in XSPH (no-slip drag, scaled by the
  boundary density), cohesion lowers the density constraint's bound, yield speed stops slow mud, solidifying
  materials freeze below `solidTemp` (frozen particles do not move and drag their neighbours), heat diffuses
  between neighbours and cools toward `ambientTemp`.
- `BasicLiquaEmitter` + `emit` (a disc layer every spacing of travel), `drainBox`, `removeParticle` (swap with last).
  On the GPU path the host re-uploads state after emitting or draining (F8 makes that incremental).
- GPU layout changed: one `state` buffer (x, v, temperature, material), `lam` 7 reals (cohesion slot packed by the
  host via `gpuLiquaPackLam`), `vtmp` 5 reals; new Heat and Material passes. Fixture adds mud and fast-cooling lava:
  fixed bit-identical including temperatures and 36 frozen particles; float temperature error 7e-5 C.
- Tests (CPU): honey and mud mean x after 1 s 3.7 vs water 4.6 kernel units; lava all frozen after fast cooling and
  the crust stays still; emitter/drain counts consistent.

### F5 (2026-12-12) ECS, persistence, Box3D bridge

- `engine/fluid/LiquaEcs.h`: components `LiquaVolume` (solver with params, SDF, particles), `LiquaEmitterLink`,
  `LiquaDrainLink`, `LiquaBodyLink` (pose from the entity's `WorldTransform`, impulse outputs per tick);
  `stepVolumes(World&)`; portable `io` for all of them. `engine/fluid/LiquaInstall.h`: `install(Simulation&)`
  registers `liqua.volume`, `liqua.emitter`, `liqua.drain`, `liqua.body` (v1) and the `liqua.step` system.
  LIQUA never moves bodies: their owner applies `LiquaBodyLink::impulse`.
- `engine/fluid/LiquaBox3D.h`: float-mode bridge to Box3D bodies (`liquaSyncBox3DBodies`,
  `liquaApplyBox3DImpulses`). Deterministic projects drive bodies from their own fixed-point integrator.
- Tests: `liqua_ecs` (save mid-run, load into a fresh Simulation, 20 more ticks with identical checksums; emitter,
  drain, buoyant impulse) and `liqua_box3d` (real Box3D boxes: 400 kg/m^3 floats at 0.245 m, 3000 kg/m^3 sinks).
  Header compiles in the float numeric mode (`-DAIVERSE_NUMERIC_FLOAT=1`).
