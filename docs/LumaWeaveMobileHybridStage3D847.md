# Stage 3D.8.4.7

Commit 314a6912a28e9ce4503c5d9bfee87fe4a61a5edb adds bounded regional snapshot diff with entity indexing, generation/revision validation, monotonic ticks and excavation journal routing. Reorder and intersection conservatively invalidate globally. Snapshot replacement occurs after journal recording; journal itself is not transactional and partial records may remain on failure. Native PHYSIS/ECS producer, cross-region routing, GPU regeneration and tests pending. No main merge.
