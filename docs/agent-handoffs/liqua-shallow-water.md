# LIQUA and the NEREID flood heightfield

## F18 · plan · 2026-12-16
Branch claude/project-thread-tf8bqe at 659626e8e75e0cb44b91be0026804bddacb35926.
Origin/main 5e16bb0805 already included after merge check. NEREID owns terrain,
flow and sorted cells through WaterFloodResource. Reuse its finite external
store and boundary ports to receive particles and return water to LIQUA.
Add persistent sub-column accounting and compare a batched GPU intake mask
with both CPU numeric modes. Scope and planned paths in the feature manifest.
Tests NOT RUN. No second surface water solver or automatic scene migration.
