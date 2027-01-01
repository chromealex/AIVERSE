---
name: nemi-mesh-fracture
description: Break closed meshes into pieces around a blow or like a pane of glass, and cut them by a plane, with closed new sides, mixed joints, mass and neighbours for physics.
---

# Meshes that break and are cut

Use this skill when a mesh has to fall into pieces or be cut while the game runs or when it is built.

- Header: `engine/fledge/Breaking.h` (`BreakMesh`, `Blow`, `BreakPiece`, `breakMesh`, `cutMesh`, `wholePiece`). The code is Fledge: `engine/fledge/breaking.fdg` over the package `geometry` (`geometry/mesh`).
- Build target: `NEMI::lib_mesh_fracture` (links `nemi_fledge`). Native modules call `nemi_native_use_libraries(target mesh-fracture)`.

## Use

- The mesh has to be closed and counterclockwise seen from outside. A mesh that is not valid gives no pieces.
- `breakMesh` with `count` 2 to 256 makes pieces around `at`: `share` of them lie within `reach` of it. `count` 0 breaks a thin pane as glass does, with `rings` and `spokes`. The same `seed` gives the same pieces.
- `cutMesh` gives the connected parts on both sides (`site` 0 in front of the plane, 1 behind it), and nothing if the plane misses.
- Triangles with `inside` 1 are the new sides: white, with the normal of the cut and a flat texture (`uv` is how often it repeats in one unit). Give them a material of their own. Outer corners next to them have `seam` 1.
- `volume` times a density is the mass; `turning` has the six moments of inertia for density 1. For a rigid body give the corners of the mesh, moved by `middle`, as points of a hull: a piece of a convex body is convex.
- `beside` lists the pieces of a blow that share a side.
- A mesh may hang on at most 50 joints; weights are mixed at a cut and add up to 255.

## Limits

- Float numbers for pictures and rigid bodies: do not give corners back to a simulation that has to be the same on every machine. Its own breaking is SHATTER (`docs/agents/destruction.md`).
- Boxes that are turned to fit, convex hulls and convex parts are in the package `geometry` of Fledge: `geometry/fit`, `geometry/hull`, `geometry/parts`.

## Check

CTest `fledge_breaking` (`tests/fledge/breaking.cpp`): closed pieces that fill the body, new sides, mixed weights, neighbours, planes that miss, wrong meshes.
