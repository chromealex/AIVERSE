# Stage 3D.8.3.2

Commit db00531aa7d74d34fe46ce3c00fc0a61e3265223 adds budgeted min/max cell pyramid with odd dimension handling and conservative unsigned lower distance to patch via enclosing AABBs at caller-selected level. Query scans all cells of that level; adaptive traversal and automatic LOD selection not yet implemented. Bounds require numerical error allowance and complete terrain coverage. Memory budget covers range payload only, not old pyramid peak. Native TerraWeave integration, local slope bounds, GPU kernels and tests pending. No main merge.
