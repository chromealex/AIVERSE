# Stage 3D.7.4

Commit 2ba0ef402322b68c3acb253da89e12739693bd2e adds bounded hash-map per-brick revisions, dirty batch application, conservative reset on incomplete batches or invalid radius, and latest-epoch fallback for unknown keys. Host must track keys before generation, supply complete ordered batches, use one consistent grid/radius per manager and coordinate epoch resets with geometry journal. Capacity bounds entries, not allocator bytes. No native ECS integration, GPU invalidation or tests yet. No main merge.
