# MACRO Stage 20I5B2b1 — physical planetary fine mesh

Canonical cross-owner handoff: [PHYSIS / TerraWeave / MACRO Stage 20I5B2b1](../agent-handoffs/physis-snowpack-stage20i5b2b1-2026-12-02.md).

Implementation: `a959794d59b87b27dfdf7218f4ac1b63b663272d`. Opt-in Q16 fine mesh up to 128x per climate cell, shared exact triangle source and existing Box3D terrain owner, old planar topology preserved. Standalone Clang/GCC UBSan PASS (2816 meshes, 15712256 triangle visits combined). Native fixture, engine, GPU, Studio and catalog NOT RUN. Production GameView rejects fine until renderer/GI/MACRO binding in 20I5B2b2. No main merge.
