# Stage 2E.2–2E.3 handoff

Dispatch commit c38c6f9f97ee4d0a518aae7b9b6a4be532964377; resource commit 393804f949904fdd008f8d0d757eae521071d230.

DepthResources allocates separate RG32F storage textures for ceil-sized levels through gfx::Device. It checks logical byte budget, rolls back unsubmitted partial allocations, exposes handles and reuses matching view keys. Explicit release requires host-confirmed GPU completion on the same device. No automatic fence tracking or retirement queue is implemented; host must retain old owners until completion. Budget excludes atlas, allocation alignment and other views.

Depth dispatch uses existing TextureResources bindings and checked dispatch. Metal adapter, shader compilation, synchronization verification, atlas packing and renderer integration remain pending. No tests or builds executed. Next: implement matching Metal kernel and complete per-view orchestration with existing retirement infrastructure. No main merge.
