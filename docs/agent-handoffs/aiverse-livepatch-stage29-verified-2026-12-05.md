# LivePatch Stage 29 — Mac verification

Mac job 31-livepatch-stage29-retry (owner Mac Studio, macOS arm64, Ninja), tested HEAD 2f072cf1470a2630393d1234c0a7d882cdd332cc (Stage 29 code 6d24d0523 + handoff b0874745b, merged with main c1631edec).

- Release focused tree: built aiverse_prisma_volume_tests, aiverse_prisma_compositor_tests, aiverse_livepatch_session_tests, aiverse_livepatch_material_tests, aiverse_livepatch_effect_tests, aiverse_markup_session_tests. CTest 6/6 passed: prisma_volume (31 new post-graph expectations included), prisma_compositor, livepatch_session, livepatch_material, livepatch_effect, markup_session.
- Debug arm64 tree with a synthetic Agent Bridge identity: aiverse_client (AiverseGame.app) built and linked, compiling GameClient.cpp (prepareLivePatchPrismaGraph, target listing), MarkupDebugHost.h, Prisma.cpp (prepareLiveGraph/publishLiveGraph, completeGraph hook). No warnings from the changed LivePatch/PRISMA files (1 unrelated warning in the log).
- Earlier job 30 (HEAD 113faefb4, main + Stage 28 handoff) also passed 6/6 and built the same Debug bridge client, the first full link of the integrated LivePatch client.

The log stays in the integrator's ops area (not committed). Still not run: running the client, GPU pipeline builds of candidate graphs, captures, Vulkan/GLES/WebGL, Windows/Android/iOS/Web packages, devices.
