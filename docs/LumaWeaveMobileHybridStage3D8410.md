# Stage 3D.8.4.10

Commit 6ba0a932d7e6c56c32a0495b7cbc41f16fd4d46c adds linear CPU reference filtering of ordered CSG edits per brick. Union/subtraction can be skipped only when expanded primitive bounds are separated beyond truncation radius plus certified numeric margin. Intersection always retained. Preserves order, validates visit/output budgets, requires complete source and ghost-inclusive brick bounds. Symmetric truncation commutes with min/max/negation. No actual spatial index, incremental upload, signed atlas integration or tests yet. No main merge.
