# Worlds of blocks in saves, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/voxel_saves.fdg` packs and reads the chunks of a world and checks the saved work of its ticks. Calls are in `exports/live.fdg`, the C++
  side in `engine/toolkit/fledge/Voxels.cpp`. `VoxelPersistence.h` and `VoxelTicksPersistence.h` only call it. The bytes of a save are the same.
- Checked, old code beside new, saves good and damaged: 28,729 results, 0 differ. A large world: writing 17.1 ms before, 16.6 ms now;
  reading 5.4 ms before, 5.1 ms now.
- Stays C++: the storage `VoxelWorld.h`; games hold pointers into it.
- Not run: `library_voxel`, `voxel_headless`, CTest, whole build, other compilers.
- Next: `BuildingInstances.h`, `BuildingCpuCache.h`, `BuildingSurfaceCache.h`.
