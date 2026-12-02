# MACRO — Stage 02 material activation contract (design only)

Branch: `feature/macro-microgeometry-20261130`. Manifest update: `898815a93e80e7e23e9b6f32e5ea87f93bf1ffb4`.
Material architecture: `4a18faf557e0247d917f39926fdb185bbfdd97be`.

Owner requested conventional on-disk mesh/material/texture assets with automatic
near-camera MACRO detail. docs/macro.md now defines opt-in profile, masks,
physical scale, stable surface chart, per-view LOD, coverage/depth ownership,
PBR and fallback. No new rendering path is implemented by this stage.
The existing Material owner in engine/render/Model.h must retain texture indices
and UV transforms. No RGB-only auto-classification or per-grain ECS state.

Skill aiverse-macro is registered in tools/skills/catalog.py and skills/catalog.json.
Manifest changed paths and skill ID updated. Catalog entry was constructed using
the inspected generator format, not by running the generator; verify on checkout.

Tests: NOT RUN. No engine checkout or backend device. No GPU or performance claim.
Next: implement persistent material profile binding, canonical surface sampler,
scene budget and descriptors; then real RHI rendering and parity/coverage checks.
