# Stage 4.11F.3H

ed14182bb13598fd18c376b1037bc94a225ede02 adds immutable per-chunk surfel reuse by source pointer identity, grid/frame/material/lighting revision and spacing checks, removal tracking, transactional refresh, logical memory cap and deterministic flattening. Lighting or material revision changes rebuild all chunks. Changed chunk extraction currently filters the full snapshot per changed chunk; flatten and GPU index rebuild remain full operations. Caller must ensure revision correctness. No native call site, direct light producer, builds/tests or main merge.
