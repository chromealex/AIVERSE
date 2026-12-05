# Universal AI — Living World Integration, Stage 6g1

Branch: feature/universal-ai-living-world-20261205
Parent: 8c6648e2f5b1d3451668a8caf6477fb35a882b65
Core source: 9eeec20f8f1f3de35cb653fba8e2e87086e2c352, 3ed297808286fae583795f6e2d280a0fdcd366b4, 372e8d01960978dadf05643215af87dd7492f40c, af9bee964d563ef01821da93b4f5a0ae409a274d, 427b52bac5c5c20262237fb3d25e8eafc97b677b, afcd2b50920f8a77cd6bede7513e7663b0f0162e.

## Delivered
Stage 6g1 source: optional server-owned system input producer in the existing lockstep relay, with a reserved system command type, confirmed-only reference simulation, bounded catch-up, and canonical command history routing. Dedicated Gather Lab server extension runs the existing LLM host pump and private spool outside simulation, admits only the authored match/content and fixed speaker, and locks the starting scripted bot slot against peer commands. Reference checksum mismatch or producer failure disables external advice. No new wire protocol; clients and replays use recorded commands without model calls. This is server-authoritative advice ingress, not a fully authoritative thin-client world server. Acceptance deferred.
- Optional generic server system-input factory, one reserved type and match-owned source. Exact future command enters the ordinary confirmation step before canonical sequence assignment and history recording. Client frames cannot submit player-zero, seat-controller or reserved system commands. Optional starting bot seat admission policy freezes when the source successfully starts.
- Dedicated server extension community-llm uses the exact Gather Lab rules and map hash, one human observer and one scripted bot seat at 20 Hz. One reference Simulation follows confirmed ticks only, without speculation or rollback. Existing LLM pump rechecks approved scope, facts, catalog, identity and request revision. It queues a future system command, never directly mutates the canonical reply component.
- One active reference match, max 6000 observed ticks, 256 commands/batch, eight reference steps/update and 256 checksum checkpoints. One private spool job; 30-second host deadline. No sleep waiting for inference on server thread. Source reset on error, mismatch or desync. Optional advice only.
- POSIX desktop project-native server build registration and startup documentation. Existing clients and replays receive the canonical command stream; no protocol change or client-side provider.
- No planning budget changes. Default LLM remains disabled.

## Changed paths
- engine/net/server/Server.h
- engine/net/server/ServerInternal.h
- engine/net/server/ServerMatch.cpp
- examples/native/universal_ai_gather/native/CommunityServerExtension.cpp
- examples/native/universal_ai_gather/native/CMakeLists.txt
- examples/native/universal_ai_gather/README.md
- docs/native-modules.md
- docs/ai-llm-host-provider.md
- docs/agent-handoffs/ai-living-world-integration-stage6g1-20261205.md
- skills/ai/aiverse-behavior/SKILL.md
- libraries/catalog.json
- docs/genre-mechanics-roadmap.md
- docs/features/ai-living-world-integration.json

## Limits and acceptance
Source commits only. No C++ compile, network loopback, hostile packet tests, actual server or Ollama execution, replay execution, security audit, CPU/latency measurement or catalog generator verification. No PASS or main merge. This is authoritative LLM command ingress on the existing lockstep relay, not a thin-client server with authoritative world state snapshots or new NPC replication. Existing authenticated hosted transport is not changed; ordinary lobby transport retains existing security properties. A bad client checksum may disable optional advice (availability tradeoff). If source factory fails, original relay input policy remains. Reference simulation and spool polling are synchronous host-side work; production scalability and asynchronous I/O are not demonstrated. One fixed demo map/cast, one provider match, no cross-match or remote provider orchestration. Actual HUD/network presentation not verified.

## Next
Consolidated feature-first acceptance: compile the accumulated native source, resolve errors, exercise full community lifecycle, hostile command admission, peer/reference checksums and replay, real local provider, Studio/desktop HUD and performance. Thin-client authoritative server integration and generic state replication remain separate work.
