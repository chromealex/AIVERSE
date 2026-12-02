# Stage 3D.6.17

Commit 43ee25a35c0be4beed758653588211c03a8df415 adds host-hook streaming executor, destination slot collision checks, retained GPU copies, missing generation callbacks and ordered pass hooks. Complete means encoding accepted, not GPU residency verified. Host must hold leases, clear destination pages, ensure stable revisions including retained pages, validate publication, submit all partial work and discard failed snapshots. No automatic arena promotion, native renderer integration, CPU fallback or tests yet. No main merge.
