# Stage 4.1

af857eed42802df4f1027b3c9b716543fa266d60 adds CPU DDGI volume descriptor, 32-byte probe metadata, grid/volume/cascade identity, checked dimensions and metadata budget, double grid-local positions and conservative revision reset. Multiple volumes can be instantiated; no registry, camera binding, relocation, update scheduling, atlas or GPU resources yet. Budget covers metadata only, not transient allocations or lighting atlas. No builds/tests or main merge. Next: probe ray generation and bounded update scheduling.
