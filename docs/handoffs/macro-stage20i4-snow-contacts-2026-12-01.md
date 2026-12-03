# MACRO Stage 20I4 — pressure contacts and fine snow tracks

Canonical cross-owner handoff: [PHYSIS / TerraWeave / MACRO Stage 20I4](../agent-handoffs/physis-snowpack-stage20i4-2026-12-01.md).

Implementation: `59d5202d1a1ae71a8b70368b2610dd11e645eeee`. Generic ECS contact load, conservative bulk-only compaction and sparse persistent fine imprints, accepted snowfall recovery, explicit plane/planet native adapters. Planar fine height and dirty updates use existing terrain mesh/collision path; planetary fine relief exposed but not yet bound to fine mesh/collider. Standalone Clang/GCC UBSan PASS (200000 bulk updates, 800000 fine samples, exact same outputs); 19 source checks PASS. Full native tests, real host contact producers, GPU/Studio/catalog/visual NOT RUN. Next: native real contact producer, actual material/vegetation/LOD, planet fine geometry and meltwater owner routing. No main merge.
