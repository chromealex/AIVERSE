# Stage 3D.8.2.2

Commit 2c56dffdf68da80c70022ff1293934af150398ff adds bounded coarse-first hierarchy cut selection using voxel-relative surface error, residency, coverage, triangle and visit budgets. Rejects repeated visited nodes and unavailable leaf coverage. Requires trusted complete roots and child partition coverage, certified errors and matching regional frame. Greedy selection may reject feasible alternative cuts; seen storage scales with input node count. Native STRATA adapter, revision tracking and tests pending. No main merge.
