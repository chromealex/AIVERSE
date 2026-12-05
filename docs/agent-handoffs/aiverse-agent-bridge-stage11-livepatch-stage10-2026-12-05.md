# Agent Bridge Stage 11 / LivePatch Stage 10 — independent gas volume appearance

Branch feature/aiverse-agent-bridge. Base 377e815f787be366ac93153f2c79db965e87d60f. No main merge.

Independent VolumeInstance owns process-monotonic publication and optical appearance, SceneVolumeWorld resolves published pure gas entries (not coupled particles). Kind Effect accepts volume-effect:PUBLICATION, same exact revision/paused rollback, size=1 only. MARKUP reports cells. GpuVolumeRenderer composes smoke/fire RGB, extinction/emission/ember intensity and sends RGB ember multiplier in spare uniform components shared by GLSL/MSL. No gas grid, clock, deposits, source or resource changes. Clear/reinit invalidate identity.

Changed: engine/fx/FxLiveAppearance.h, engine/fx/SpectraGpuVolumeRenderer.h, engine/fx/SpectraVolumeRenderShaders.h, engine/fx/SpectraSceneVolumeWorld.h, engine/livepatch/EffectPatch.h, apps/client/ClientFx.h, apps/client/GameClient.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended existing effect fixture for strict address parsing, optical composition, transparent/neutral cases and invalid size. Tests NOT RUN; no native build, actual GPU readback, paused screenshot, six-platform or catalog verification.

Shared GPU arena inspected: current rendering is homogeneous. Independent per-source appearance requires generation-safe per-slot channel, safe publication on ordinary and paused frame, compacted index mapping and non-destructive failure semantics. Documented design constraint; not implemented. Next implement that, graph pool/volumetric particle owners, reversible emission graph migration, then PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
