# Stage 3A.3

Commit e9d41b0e59e05ab67dc0aaa1fd658994fdf56f03 adds multi-camera/world desired brick union and incremental load/unload deltas. Admission is transactional on maxBricks overflow. Limits: 32 views, 16 levels, radius <=8; same world must use identical grid origin and voxel scale. No priority ordering, asynchronous job cancellation, actual residency or GPU uploads yet. Planetary frames and tombstones remain pending. No builds/tests or main merge.
