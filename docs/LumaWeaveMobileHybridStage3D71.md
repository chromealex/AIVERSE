# Stage 3D.7.1

Commit 3cca06dd137df3372ba7bb7166e776b8908f923a adds bounded region-local dirty AABBs, world/region filtering, ghost margin and influence radius, CPU clipmap invalidation and global fallback on overflow/invalid bounds. Finite influence is only correct for a field clamped to that radius; existing unbounded generator requires global invalidation until clamping is implemented. Host must propagate invalidation to GPU snapshots and neighboring planetary regions. No ECS event integration or tests yet. No main merge.
