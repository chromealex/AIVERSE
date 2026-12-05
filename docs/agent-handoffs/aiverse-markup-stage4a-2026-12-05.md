# MARKUP Stage 4A — native Metal verification of the Stage 3B opaque replay

Branch: feature/markup-dec05 (from main 33aa0f495). Tested SHA 20cc1cb53d48082725e10835c2159751bbd15c29.
Commits: 8bb43fcdf (fixture + CTest), 6a4c5b49f (settled warm-up, all-failures reporting), 20cc1cb53 (compare HDR/depth, report display).

Changed: tests/markup/markup_opaque_native.cpp (new), CMakeLists.txt (markup_opaque_metal on macOS; markup_opaque_vulkan where aiverse_gfx_vulkan exists; Release exits 77), docs/markup.md, docs/features/aiverse-markup.json, docs/evidence/markup/stage4a-mac-20cc1cb53.{log,json}.

Fixture: production Renderer3D + PRISMA (HDR), real Metal device, 96x96 orthographic known rigid scene (two overlapping opaque PBR quads with explicit generational ECS identity — same index, different generation — and one identity-free quad; pixel-aligned edges).

Evidence (owner Mac Studio, Apple M3 Ultra, Debug arm64, tests on):
- Job 31 (8bb43fcdf): fixture aborted in its own first-frame determinism precheck; no replay reached.
- Job 32 (6a4c5b49f): all replay properties passed — owner A 1728 px, B 1152 px (exact), colourMismatch=0, depthMismatch=0 (bitwise), unresolvedCovered=0, no hidden owner, region mark inside B reports only B; stale serial/epoch and consumed results rejected; recycled generation refreshed on cached static packets; size mismatch / custom opaque blocker / no-identity declined; retirement pending=0, orphans=0, enqueue failures=0, renderer live textures 10/10. HDR and depth byte-identical in every frame. Failed only because the PRISMA display output differs ~4.8k px between two stationary frames even WITHOUT a MARKUP request (frame-indexed post), so it cannot attest main-pass restore.
- Job 33 (20cc1cb53, display reported not compared): markup_session Passed, markup_opaque_metal Passed (4.43 s), RESULT 0. The Debug client with bridge identity (aiverse_client) built in job 32.

Not verified: interactive packaged Debug client, Vulkan desktop variant (registered, not run), Android A05s Vulkan, transparency/HUD/post ownership (Stage 3B scope unchanged). docs/markup.md was edited after the tested SHA (documentation only).

Next: merge main (LivePatch Object/Model/Sound kinds), Stage 5A/5B on-device developer edits (inspector on livepatch::objectPatchSchema, local proposals through the existing Session, history thread with carry-over states), then the repro bundle, then the remaining owner list.
