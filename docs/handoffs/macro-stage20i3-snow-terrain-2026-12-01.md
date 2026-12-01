# MACRO Stage 20I3 — dynamic snow terrain

Canonical cross-owner handoff: [PHYSIS / TerraWeave / MACRO Stage 20I3](../agent-handoffs/physis-snowpack-stage20i3-2026-12-01.md).

Implementation: `fc670b96c9c6ef942da9d71b554c14a001130d1d`. Opt-in planar and planetary derived snow-top geometry/collision publication via existing TerraWeave/GameView/Box3D owners. Exact standalone lattice oracle PASS on Clang and GCC (800000 sample checks), 20 static checks PASS. Full engine, real native renderer/collision/Studio tests NOT RUN. Contact compaction/tracks, material/LOD, detailed terrain/caves and meltwater routing remain. No main merge.

Finalization: both exact standalone binaries rerun PASS; 19 focused source checks repeated PASS. See canonical handoff.
