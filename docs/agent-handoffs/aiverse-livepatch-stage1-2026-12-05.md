# LivePatch Stage 1 — paused transaction foundation

Branch: feature/aiverse-livepatch. Base MARKUP 7de463ddbe0ca7194c3e263f2c6906856e8bd3c8. Separate branch created from MARKUP to preserve integration context; no main merge or rebase. Main synchronization remains for integrator.
Roadmap aa0f9e0aab020a729d9455d465df0081d4cc7d4d, manifest 13dc9f79978fd3c0b0e16e520363df83a8c76642, policy 0f6e03c7b7516a3bf6169f1a72d67633599c068b.
Core 70838b45c9ccac29ba9f2445d71e335d901b2aaf, duplicate IDs 806c47587a1788c40d0eb40552304be662bfb7ed, adapter 9815f604ce04daada70dcb7c7a293c5e2c67d4da. Fixture b1e63ebad339702f9e2c552627f13ab3815c8311, CTest 01302cd514f7ab46ae52f89a748eb54b39d5d55c, skill 1abcdb1e8a3d00b0c466173cb41e87e9f74140c1, fixture cleanup a9ebcdf9e838cb5088edaa62275834aa227deac0, docs 9af98e9bce2928b12e896f814bdb197cebbbdd42.

Implemented owner-thread portable session and typed presentation settings adapter using existing HotReload store. Validate build/project/session/epoch/tick/base revision, bounded payload and patch IDs, explicit required verifier, local approval, staged preview, accept/rollback, failed rollback and recovery pause gate. The host must enforce a fresh nonce and exclusive owner lease, authoritative pause and safe point, supply real cryptographic verification and consult resumeAllowed. No second simulation, no arbitrary code execution, no listener. Adapter example exercises actual HotReload but no runtime owner is wired. No GPU or ECS modification.

Changed engine/livepatch/LivePatchSession.h, LivePatchSettingsAdapter.h; tests/livepatch/livepatch_session.cpp; CMakeLists.txt; skills/core/aiverse-hot-reload/SKILL.md; docs/livepatch.md, docs/features/aiverse-livepatch.json, docs/devlog/systems.json, docs/agents/feature-policy.json.

Tests NOT RUN. GitHub contents source commits only. CTest fixture registered, no native build, real authentication, package, hardware, catalog verification or Release inspection. No feature readiness claimed.

Next: bind existing MARKUP pause owner and session scope; implement a dedicated paused presentation frame path (no gameplay ticks or commands), actual reversible material/texture resource owner adapter, before/after captured frames and explicit local accept/rollback. Then authenticated development relay and Debug-only packaging, Android acceptance. Existing mountPack is additive; do not claim rollback through it. Native C++ currently static; ABI/hot replacement or checkpoint restart are separate later stages. Read relevant owner contracts before edits. Keep user state and privacy intact.
