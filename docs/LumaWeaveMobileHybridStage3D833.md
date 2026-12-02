# Stage 3D.8.3.3

Commit a9d2f2e5977ed0750c95383774779ce5ed0b9448 adds best-first min-heap traversal of min/max terrain AABBs, target level and node evaluation budget. Frontier minimum remains a lower bound when budget runs out, subject to conservative numeric allowance. Heap memory scales with visits. No exact surface distance, automatic target LOD, sculpt invalidation, native TerraWeave integration or GPU kernels yet. No builds/tests or main merge.
