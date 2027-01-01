---
name: nemi-geometry-algorithms
description: Hulls, triangulation, clipping, Voronoi, rays, distances, overlaps, contacts and sweeps of simple and convex shapes, in Fledge.
---
# Geometry

The algorithms are in Fledge: package [geometry](https://github.com/chromealex/fledge/tree/main/packages/geometry). The engine has no C++ of its own
for them any more.

1. Add the package to the project of the module: `fledge add https://github.com/chromealex/fledge --path packages/geometry`.
2. Take the module that fits:
   - `use geometry`: exact, whole numbers. Orientation, segments, convex hull, point in polygon, triangulation, simplification.
   - `use geometry/plane`: f64. Clipping of convex polygons, Voronoi, Delaunay, simplification with a tolerance.
   - `use geometry/space`: rays against boxes, spheres, planes and triangles, nearest points, overlaps, moving spheres and boxes.
   - `use geometry/convex`: bodies given by their corners. `relation`, `distance`, `contact`, `clip_faces(…)`.
3. `fledge outline` on a module lists its functions with their types; the README of the package has examples.
4. Handle `none` (a value that is not valid) and `Unknown` (rounding or `rounds` ended the search). Unknown is not "apart".

C++ that is not moved yet asks for two convex bodies with `fledge::convexPair` of `engine/fledge/Convex.h`: the distance and the nearest points, or
the depth and the normal. Do not write new geometry in C++.

Coordinates are at most 1e9 either way. Results are the same on every platform, also those in f64.

Tests: `fledge_convex` (CTest) and those of the package.
