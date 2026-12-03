# MACRO Stage 20I5B2b2a — exact planetary snow leaf rendering

Canonical cross-owner handoff: [PHYSIS / TerraWeave / MACRO Stage 20I5B2b2a](../agent-handoffs/physis-snowpack-stage20i5b2b2a-2026-12-02.md).

Implementation: `a598d7147c101cbfb41e26f89221f0d53fdd25c4`. Existing PlanetRenderer/GameView physical leaf publication source, no CDLOD fallback for affected bodies. Standalone Clang/GCC UBSan PASS (1200 regions, 3384968 exact source triangle comparisons combined). Full native/recording-RHI/GPU/Studio/catalog NOT RUN. GI/MACRO coating and fine presentation queries pending 20I5B2b2b. No main merge.
