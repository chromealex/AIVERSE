# Fledge, core: ways in three dimensions

The searches through spaces of cells come from the package `navigation` of Fledge. `engine/fledge/space_ways.fdg` passes them bricks of cells, links
and ways as rows of numbers, `engine/fledge/SpaceWays.h` is the C++ side.

- Deleted from `engine/nav`: `SparseVolumeHierarchy.h`, `SparseVolumeFlowField.h`, `SparseVolumeAnyAngle.h` and the A* of `VolumeNavigation.h`. Nothing
  outside of tests and GPU twins used the first three; `findVolumePath` keeps its name and its results for the bots library.
- `SparseNavVolume.h` stays as the source of cells until `engine/spatial` moves: it holds data and makes the words for the kernels. `navSpace` turns it
  into a space whose cells start at its lower corner. What the hosts of the kernels need from the deleted headers is in the three `GpuSparse*.h`.
- `fledge::spaceRooms` gives the doors, steps and costs of the bricks, which the kernel for regions reads. It uses names of the package that start with
  `_`: look at it when the package changes. The bounds of a volume must start at a brick there.
- Gone without a replacement: repairing regions and fields after a change (make them again), `sample` of a field at a position, how many crossings a line
  makes, chains of abstract nodes. Nothing used them.
- Each call prepares the space again. For many ways use one call of `spaceWays`.
- `volumeLineClear`, `buildVolumeGrid` and the smoothing in `findVolumePath` are still C++: they work with `Vec3` in both numeric modes.

Checks on Linux x64: old C++ against Fledge on 540 random spaces with links, filled and free: about 3600 ways of each of the five kinds, 900000 cells of
fields, 3000 straightened ways, doors and costs of 2288 bricks: all the same. `tests/fledge/space_ways.cpp` holds digests; the same test linked with the
old C++ gives the same nine. `nav_sparse` compares costs with a plain Dijkstra.
Time against the old C++: cheapest, free and lazy ways 0.6 to 0.8, fields the same, regions with preparation about half.

