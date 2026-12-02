# Stage 3D.7.5

Commit 7a1cac559c129263e079a1a9df3839d30c59459e adds bounded geometry metadata registry, world/entity identity, generation and mesh revision checks, spawn/update/despawn journal integration and static/dynamic regional enumeration. One entry per world/entity; multi-region geometry needs host splitting or extended identity. Linear scans, no triangle ownership, native ECS subscriptions or BVH refit yet. Host must supply world bounds and monotonic identifiers. No builds/tests or main merge.
