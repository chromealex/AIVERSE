# Stage 4.11F.3X

b1e60e97a490bc1fbdad07c2e09a9a28d4cb8142 adds GPU grid owner, bounded cell/index buffers, revisioned upload, fence-gated lifetime, max local+global list width and indexed/dense dispatch selection. Indexed shortening requires explicit caller certification of coordinate validity and conservative CPU/GPU boundary parity; no automatic certification yet. Caller must keep selection and tile coverage consistent across a complete update. Runtime integration, zero-light path, directional lights and native integration remain pending. No builds/tests or main merge.
