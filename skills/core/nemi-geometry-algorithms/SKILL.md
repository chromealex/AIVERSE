---
name: nemi-geometry-algorithms
description: Rays, distances, overlaps and penetration of simple and convex shapes; where planar geometry, contacts and sweeps are now.
---
Planar geometry (orientation, hulls, triangulation, simplification, clipping, Voronoi, Delaunay), contact faces with their cache, and sweeps are in Fledge: package [geometry](https://github.com/chromealex/fledge/tree/main/packages/geometry), modules `geometry`, `geometry/plane`, `geometry/space`, `geometry/convex`. Their C++ is deleted. Write new code against the package.

What is still C++, until its last user (the check of the GPU convex query) moves: namespace nemi::lib::algorithms, NEMI::lib_geometry_algorithms.

Geometry3D.h: rayBox/raySphere return forward parameter intervals; rayPlane and rayTriangle return forward hit parameters, triangle barycentric u/v. Direction need not be normalized. Box/sphere overlaps include touching. closestPoint requires valid box. Floating point, not lockstep. No tests yet.

GeometryDistance.h: closestPoint for segment/triangle (including degenerate triangles), segmentDistanceSquared, capsule-sphere/capsule-capsule overlaps and 15-axis OBB SAT. OBB axes must be orthonormal. Closest point helpers require finite bounded input. Floating point, no lockstep guarantee. No tests yet.

GeometryConvex.h: convexSupport, bounded convexIntersect (GJK, four-state result; tolerance contact), sweepSpheres constant velocity. Indeterminate must not be treated as separation. EPA not implemented. No build/tests.

GeometryEPA.h: convexEPA accepts four actual Minkowski support vertices strictly enclosing origin; returns depth and outward A-B normal on convergence. Caller supplies simplex; current GJK API does not expose it. Invalid/Indeterminate are explicit. No tests.

convexIntersect optionally exports a strict enclosing tetrahedron; convexPenetration automatically invokes EPA when available. Lower-dimensional or early tolerance contacts may yield Indeterminate for penetration even when intersection is known. Witness points remain unimplemented. No tests.

convexPenetrationExpanded attempts a strict tetrahedron from 26 sampled directions on Indeterminate. This is incomplete and can still fail. convexSupportPair returns extreme points, not contact witnesses. No tests.

convexContact uses sampled enclosing seed with support provenance and EPA barycentric witness interpolation. Check hasWitness independently of status; fallback may return penetration without witnesses. Witness pair is not a manifold. No build/tests.
