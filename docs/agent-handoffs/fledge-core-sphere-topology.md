# Cube and geodesic sphere topology
Core, claude/project-thread-85kgdi.

Implementation 2e7e14f214. Compared engine/spatial/CubeSphere.{h,cpp},
SphereTopology.h and engine/core/FixedMath.cpp. Shared cube queries now cover
degenerate inputs, face crossings, tangent and bounded rotation, and sorted
windows. The topology adapter bakes ordered adjacency and chord costs.

tests/fledge/modules/sphere_topology_test.fdg matched native hashes in fixed
and float (17/17 each including imports). Sides 0, 3, 8 and 17 cover centres,
areas, picks, offsets, successors, costs and movement including antipodes.
Sampled windows every third cell and compared tangents. Module suite passed
sphere_topology, planet_height_rows, process_banks, grid_host, map_requests
and process_planet_physics. Fledge check passed.

Release CPU, four alternating pairs of nine timed runs after warmup, building
and baking sides 48 through 51. Work sum 13762666 in both. Median C++ 11450 us,
Fledge 10371 us. No GPU measurement. Keep C++ until remaining clients switch.
Progress 31.3% switched, 58.1% written. Next verify float planet AUTO.
