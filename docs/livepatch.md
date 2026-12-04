# AIVERSE LivePatch — paused debug runtime updates

LivePatch is a universal development-only transaction boundary for agent-authored changes to a running packaged Debug build. It is not a new game mode or a simulation authority. Production Release clients must not include the transport, UI or mutation adapters. Stage 1 is a portable native API, not a connected runtime feature.

## Session and patch transaction

The owner opens a session with the actual immutable build SHA, project content identity, unpredictable host-generated session ID, runtime epoch, and current tick. The host proves local authority, an acquired existing pause, and a safe owner boundary outside active ECS iteration and GPU passes. The host must provide a fresh nonce for every session. Neither a request nor a remote boolean constitutes authority.

A signed patch envelope identifies the same scope, paused tick, base patch revision, unique patch ID, payload SHA-256, typed kind and logical resource target. A trusted verifier must authenticate the complete canonical envelope and verify payload bytes, permitted sender and session. The coordinator does not implement cryptography or a network protocol; no permissive production verifier exists. Reject absent verifier, wrong build/project/session/epoch/tick/revision, unsupported targets, malformed IDs and repeated staged IDs. Bound payloads to 16 MiB and accepted stage IDs to 256 per session.

`engine/livepatch/LivePatchSession.h` owns the lifecycle on the native owner thread:

1. Stage: validate and authenticate; resource adapter parses/prepares candidate without modifying the live resource.
2. Preview: a local user action selects the exact staged patch ID. At the same paused tick and owner barrier, publish the prepared transaction atomically and increment revision.
3. Accept: keep the live result and release the old prepared transaction; no resume is issued by the coordinator.
4. Rollback: restore prior owner state, increment revision again, and release the transaction.
5. Discard: release only an uncommitted candidate.

One staged/preview transaction at a time. The runtime must consult resumeAllowed before releasing its pause. Failed rollback retains preview. If an adapter cannot prove that a failed publication/rollback left live state unchanged, report Indeterminate and retain the pause in RecoveryRequired. Only a verified checkpoint restoration or destruction of the old owner can clear recovery. Never rollback into a replacement world or auto-resume from a transport callback.

## First owner adapter

`LivePatchSettingsAdapter.h` wraps the existing `aiverselib/runtime/HotReload.h` for explicitly registered presentation settings, with typed parsing/validation, old-value retention and expected owner revision on publish/rollback. The host must lease the HotReload slot exclusively from preparation through accept/rollback, including pending state. There is no independent settings store, no ECS mutation and no second clock. Other kinds are enumerated for future explicit adapters; no default handler. No material/texture/graph owner has been wired yet.

## Runtime integration plan

- MARKUP currently displays a frozen texture and skips the ordinary GameClient frame. Add a dedicated paused presentation frame path that cannot step simulation, run gameplay commands, or advance deterministic ECS time; update existing resource owner jobs independently of the paused simulation. Re-capture the corrected view with fresh frame serial and the same tick, preserve before/after, reject stale evidence. Serialize pause lease with MARKUP and block Resume during a staged/preview/recovery transaction.
- Start with one actual resource owner (material/texture graph), using existing safe publication and GPU retirement. Add reversible candidate asset pack overlay; existing mountPack is additive and is not sufficient for rollback. Validate and pin resource dependencies and commit only after GPU preparation succeeds.
- Add a debug-only authenticated development relay with host-issued pairing, scoped sender permissions, bounded transfer, replay protection, hash verification and explicit local approval. No arbitrary remote filesystem paths, shell commands or unrestricted script/native code loading. No release listener or embedded credentials. Device-side UI must show incoming patch description, status and rollback before resuming.
- Then extend typed adapters to shader graphs, VFX, animation and UI/Lua where owner contracts permit. Deterministic gameplay changes require existing authority commands and explicit state migration/rollback, not a filesystem hot reload.
- Existing native C++ modules are statically linked (docs/native-modules.md). Native hot swap requires a separate compatible ABI, state migration and platform support. For restricted mobile platforms and engine core changes use a new build with verified checkpoint restore. Do not promise arbitrary in-process native code substitution on iOS/Android.

## Verification

Portable fixture `livepatch_session` (target `aiverse_livepatch_session_tests`) covers the transaction model, typed HotReload settings, invalid scope/tick/revision, unauthorized inputs, duplicate IDs, preview accept/rollback, discard and recovery. The verifier in tests is a synthetic allow/deny fixture, not real authentication. No tests have been run in this stage. No connection to MARKUP, remote delivery, packaged Debug acceptance, Release exclusion proof or native GPU acceptance yet.
