# AIVERSE Agent Bridge

Universal development feedback and patch-proposal mailbox for packaged Debug games and AI agents. No model-provider-specific game code. MARKUP supplies captured evidence; LivePatch remains the only local publication/rollback authority. Agent Bridge does not execute received content, edit source files, start an AI turn, approve a patch or resume the simulation.

## Stage 1 implemented source

- tools/agent_bridge/store.py: private SQLite mailbox, operator-created development sessions bound to build SHA and project hash, separate random agent/device bearer credentials stored as SHA-256 digests, expiry/revocation, session/role checks on every operation, immutable feedback frame identity and idempotent IDs, paired original/annotated PNG bytes and bounded task text. PNG extent/header checks only, not a full decoder. Per-session and global logical payload quotas; expired/revoked sessions can be purged by the operator. SQLite disk/WAL space and backups need their own operational limits and deletion policy.
- tools/agent_bridge/server.py: official MCP Python SDK adapter, local stdio or loopback Streamable HTTP with scoped bearer verification. HTTP deployment requires an explicitly configured real HTTPS endpoint and issuer, trusted TLS proxy or private supported tunnel, DNS/Origin/Host restrictions, request/rate limits and a reviewed operational auth setup. Fixed bearer credentials are a private development bootstrap; no OAuth login, token issuance endpoint or provider account linking implemented. Do not expose the prototype to the public internet until deployment/security acceptance.
- tools/agent_bridge/package_plugin.py: generate portable Agent Plugins manifest, MCP configuration and a feedback workflow skill for a supplied HTTPS /mcp URL. No credentials in the package, no published plugin or invented live URL.
- Local operator import-bundle reads the existing MARKUP task.txt, original.png and marked.png. The operator supplies frame epoch, serial, tick, patch revision and id from the genuine capture. It is not a native phone uploader. No device-facing C++ or build pairing integration yet.

## Tool contract

Agent credential (one paired session only): bridge_session, markup_list_feedback, markup_get_feedback, markup_get_screenshot, livepatch_propose, livepatch_list_results. Screenshot uses MCP image content; platform-specific display/image limits require acceptance. Device credential: bridge_session, device_submit_feedback, livepatch_list_results, device_get_patch, device_report_patch. Every role check is enforced by the store, not merely by a prompt. No administrative MCP tool. Do not hand device credentials to a chat.

Patch proposals are typed, bounded payloads linked to stored feedback; envelope build/project/session/epoch/tick/baseRevision and SHA-256 are formed by the server, not trusted as arbitrary agent inputs. Stage 1 proposals were unsigned; Stage 4 authenticates delivery with scoped HMAC. A digest alone is not authentication. The device must independently verify a trusted authenticated delivery/envelope and current scope, prepare a supported owner adapter, and obtain local approval. Do not treat a queued proposal or a device-reported receipt as proven execution. Only the device can record terminal outcomes; conflicting duplicate receipts are rejected. No executable module kind, remote shell or arbitrary filesystem path target.

## Host commands

Use a private operator-owned database and environment-provided scoped credentials. Do not paste credentials in chats, commit them, log them or embed a long-lived token in the shipped binary.

```sh
python3 tools/agent_bridge/server.py --db "$BRIDGE_DB" create-session --build "$BUILD_SHA" --project "$PROJECT_HASH"
python3 tools/agent_bridge/server.py --db "$BRIDGE_DB" serve --transport stdio
python3 tools/agent_bridge/package_plugin.py --endpoint "$BRIDGE_HTTPS_MCP_URL" --out "$PLUGIN_OUTPUT"
```

Install the optional pinned host SDK from tools/agent_bridge/requirements.txt in an isolated virtual environment before serving MCP. For stdio the launcher securely injects AIVERSE_BRIDGE_TOKEN, agent role only for AI clients. For remote HTTP configure the real HTTPS endpoint and issuer and run serve --transport streamable-http --public-url "$BRIDGE_HTTPS_MCP_URL" --issuer "$AUTH_ISSUER". Fixed-token connections need a client capable of bearer credentials. OAuth-only clients need a future proper authorization server integration. The portable package is a private scaffold; public ChatGPT plugin submission requires the current platform review/auth requirements and actual server deployment. The dependency is MIT, host-only, pinned to mcp 2.2.0; transitive lock, license notices and installed SDK validation are pending. No new runtime dependency in Release.

## AI integrations

- ChatGPT/Codex: custom MCP connection and portable plugin package; private connection/tunnel as supported. Cloud chat must explicitly call the tools; arbitrary external push into an existing conversation is not promised.
- Claude / Cowork: remote MCP connector with reachable HTTPS and supported credentials. Claude Code/Desktop local MCP can launch stdio. Other MCP clients (Cursor, Gemini CLI, Copilot, Nexus) can use their supported MCP transport and auth; compatibility not tested.
- Event-driven wake-up is a separate host adapter for active agents supporting that capability. No polling/wake-up or conversation injection implemented. For normal chats, user asks to check the paired feedback.
- Future native device pairing: short-lived pairing code, consent, runtime epoch, debug packaging, TLS, durable upload retries, polling and local patch verification. Do not reuse the existing game net protocol for an independent development service. Reuse MARKUP and LivePatch owners; no duplicate game authority. Add scoped event streaming and authenticated agent session leases before supporting multiple agent writers.

## Stage 2 — paired Debug device (initial Android integration)

The initial regular standalone Android game client can now be packaged with an explicit Bridge origin and nonsecret build/project identity:

```sh
aiversebuild --project "$PROJECT_ROOT" --target android --config Debug \
  --bridge-origin "$BRIDGE_HTTPS_ORIGIN" --bridge-build "$BUILD_SHA" \
  --bridge-project "$PROJECT_HASH"
```

The packaging caller supplies and is responsible for matching the actual source SHA and project hash; these are configured identifiers, not a cryptographic attestation of the APK. The origin must be HTTPS with no path/query/credentials. Agent Bridge UI and device code are opt-in Android Debug compile definitions, not an ordinary Release client. Actor, voxel, scene-only and other native hosts are not integrated yet.

For the private development gateway, run the MCP host and the separate device API over the same private database. The device API binds only loopback:

```sh
python3 tools/agent_bridge/device_http.py --db "$BRIDGE_DB"
```

A reviewed TLS gateway must route /mcp to the MCP process and /v1/pair, /v1/feedback, /v1/patches, /v1/patch, /v1/receipt, /v1/relaunch, /v1/local-patch and /v1/patch-state to the loopback device service. Configure trusted HTTPS, no redirects, rate/time/body limits and no sensitive request logging before exposing it. No such deployment is supplied or running. The standard-library device service is an initial private prototype, not a hardened public server.

Pairing: an agent calls bridge_create_pairing using its own session credential. The server issues a random 128-bit, five-minute, single-use pairing code scoped to the build/project. User enters it in MARKUP on the intended device. Redemption invalidates the legacy device credential and issues a new bearer credential in memory; no token baked into an APK, no token persisted. A paired or previously used session cannot be re-paired; create a fresh session after process restart/disconnect or a lost pairing response. The code is a secret capability; disclose it only to the intended operator. QR scanning is not implemented.

MARKUP sends task text and two PNGs only after the user presses Send to Agent. It uses the existing Android platform HTTPS stack, with redirects disabled and bounded reply sizes; worker results are transferred to the UI owner without borrowing the runtime. Stable feedback IDs support explicit retries. The current unbound LivePatch revision is zero. While the exact submitted frame and tick remain current, the client polls queue metadata every five seconds. Download proposal retrieves one pending proposal for that feedback, verifies build/project/session/epoch/tick/revision, typed logical target and SHA-256, then retains opaque bytes in memory as quarantine only. Close clears the frame-specific proposal. Nothing executes or automatically applies. Hash verification over TLS is not a signed envelope or LivePatch verifier; owner preparation, actual application, rollback and terminal receipts from the game remain future work.

Stage 3 extends the same client and constraints to all six packaged platforms; see below. Agent clients remain provider-independent. The ordinary chat still must call MCP tools; no automatic chat wake-up, OAuth login or deployed connector/plugin yet.

## Stage 3 — platform-neutral Debug integration

The same `engine/agent_bridge/DeviceClient.h` and MARKUP panel are enabled in the regular standalone game host on macOS, iOS, Windows, Linux, Android and Web. No separate agent protocol or genre-specific implementation. The packager forwards the three nonsecret Bridge flags for every target (including all), clears cached flags when omitted, and preserves Debug in the generated Windows build script. CMake attaches them and the existing encoding library only for Debug. Other game hosts (actor/voxel/scene-only), Studio and actual LivePatch owner application remain separate integration work; scene-only configurations explicitly refuse the opt-in rather than pretend support. The source identity is still supplied by the packaging caller, not an attested binary hash.

Each existing HTTPS backend implements the same opt-in no-redirect and bounded-response contract: Android HttpURLConnection, macOS/iOS ephemeral NSURLSession data delegate, Windows WinHTTP redirect policy, Linux libcurl write callback, Web streaming browser Fetch with redirect:error, AbortController and omitted credentials/cookies. Unsupported stacks return false rather than route to an insecure alternative. Browser support requires a secure hosting origin, streaming Fetch and a reachable TLS gateway. The Web client uses the same C++ DeviceClient; only the transport adapts to browser APIs.

For Web, configure the exact trusted HTTPS game origins on the loopback device service:

```sh
python3 tools/agent_bridge/device_http.py --db "$BRIDGE_DB" --web-origin "$GAME_HTTPS_ORIGIN"
aiversebuild --project "$PROJECT_ROOT" --target all --config Debug \\
  --bridge-origin "$BRIDGE_HTTPS_ORIGIN" --bridge-build "$BUILD_SHA" \\
  --bridge-project "$PROJECT_HASH"
```

The gateway forwards OPTIONS and POST and preserves the exact Origin, CORS response and Authorization headers. The device API accepts preflight only for known routes, POST and the permitted headers. No wildcard, null or HTTP origins. Native calls without Origin retain normal bearer authorization; CORS is not authentication. Never use public unrestricted reverse proxy deployment. Actual builds still require the appropriate platform toolchains; all is not a promise that a single host can build every target.

Same feedback/receipt, pairing, pause, polling and quarantine semantics on each platform. No real signed patch execution or automatic chat wake-up. Existing capture/clipboard/GPU capabilities are separate; an unsupported screenshot or host must fail honestly, not send a guessed image.

## Stage 4 — authenticated local PBR preview

Device patch download now includes a two-minute HMAC-SHA256 receipt (canonical ASCII fields: domain, feedback ID, build SHA, project hash, session ID, runtime epoch, patch ID, payload SHA-256, base revision, tick, kind, target, expiry; newline-separated). The device credential is a session-scoped symmetric key; trust the configured HTTPS gateway, not arbitrary remote code. Authentication does not establish a safe resource mutation. Device revalidates the envelope, bytes and expiry at explicit local stage; older unsigned replies are refused. No credentials in agent tools.

The common MARKUP host now advertises bounded resident plain PBR material candidates, queues Preview patch at an owner safe point, automatically refreshes the paused image, enables Accept only after verified refresh, and supports Rollback. See docs/livepatch.md for exact target/payload. A terminal accepted/rejected/rolled_back/failed result is sent using the device credential and retried in memory, including after leaving MARKUP. Receipt loss does not change local state. Disconnect is refused while a preview or pending receipt is active. Only Material scalar parameters are supported; all other proposal kinds remain unbound. One preview per original capture; new capture for next edit. No actual deployment or hardware evidence.

## Stage 5 — procedural texture proposals

Authenticated Kind Texture now selects the shared asynchronous Texture Graph adapter on the existing appearance owner. See docs/livepatch.md Stage 4 for exact bounded payload and output format. Local Preview authorizes preparation; while pending the original material and pause remain, with Cancel preparation. Ready candidates publish only at the owner barrier, then the existing verified paused refresh and accept/rollback. No new transport or platform-specific client. Stage 6 adds CPU fallback; arbitrary imported images and real multi-platform acceptance remain pending.

## Stage 6 — CPU/GPU Auto

No protocol or plugin changes. The same authenticated Texture proposal uses the shared capability/work heuristic, native GPU generation or CPU evaluation, and falls back on a drained pre-publication GPU failure. CPU uploads reuse the appearance image transaction and original pins. Baseline Web without threads evaluates on an owner callback and may briefly stall UI. Actual upload/rollback and device acceptance on all six platforms remain unverified. See LivePatch Stage 5.

## Stage 7 — ready-made image payloads

The same authenticated Texture proposal accepts LPIMG1 binary PBR image sets in addition to procedural JSON. Use tools/agent_bridge/pack_texture.py in the matching source checkout to create payload bytes or --base64 output for livepatch_propose. Device receives image bytes, not local file paths. Initial support is equal square 8..1024 opaque PNG maps (JPEG only color/emissive), with aggregate encoded and decoded budgets. See LivePatch Stage 6 for canonical framing and target identity. The generated plugin skill advertises the packer. No new transport, public plugin, deployment or platform acceptance. 

## Stage 8 — Shader Graph proposals

Kind ShaderGraph selects the same authenticated resource-preview transaction. Send the exact advertised material publication/version and a bounded material-domain fragment Shader Graph v1, as described in LivePatch Stage 7. The existing renderer warms old/new pipelines before publication; on failure or cancellation the last-good material remains active. All six platforms share this contract; actual backend pipeline readiness depends on the device. No raw GLSL/MSL, external dependency upload or vertex deformation in this stage. No transport change or device acceptance.

## Stage 9 — SPECTRAFX Effect proposals

Kind Effect now supports exact resident effect:ID targets from MARKUP's active CPU billboard list, with publication/version and bounded tint/size payload as specified in LivePatch Stage 8. Uses the same HMAC scope, pause, preview/accept/rollback and receipt contract. Whole effect, not a per-particle or screen-region edit. No emission graph replacement, GPU pool or volume changes in this stage. No transport change or device acceptance.

## Verification

python3 tests/agent_bridge/test_store.py

Fixture covers role and session isolation, persistence, duplicate IDs, patch envelope/digest and receipt transitions, revocation/purge and credential-free package generation. Stage 2 adds pairing expiry/rotation/single-use and loopback device HTTP roundtrip fixtures (python3 tests/agent_bridge/test_device_http.py). Stage 3 adds native constrained HTTP redirect/size fixtures and Web CORS allowlist/preflight fixtures. Tests not run on this branch. SDK tools/list/call, real HTTPS gateway, actual chat installation, all six platform builds/devices/browser, Release exclusion and LivePatch integration remain unverified. No readiness or publication claim.


## Stage 10 — Dedicated GPU billboard Effect proposals
MARKUP exports gpu-effect:PUBLICATION for dedicated GPU/twin playback owners; exact publication must match candidate. Existing auth, preview, accept/rollback and receipt apply. No shared GPU pool, crystal, graph or volume edits. See LivePatch Stage 9. Native acceptance pending.


## Stage 11 — Independent gas volume Effect proposals
MARKUP exports volume-effect:PUBLICATION with exact identity, cell count and optical tint/opacity. Size must equal 1. Only published independent gas volumes; no grid or coupled particle mutation. Same authenticated local preview/rollback. Shared pool per-source appearance remains pending. See LivePatch Stage 10.


## Stage 12 — Shared GPU billboard Effect proposals
Existing gpu-effect:PUBLICATION covers individual live sources in homogeneous GPU arenas. MARKUP discovers these alongside dedicated GPU/twin owners. Same authenticated paused preview, receipt and rollback. Per-slot visual data preserves shared simulation and draw batching. Appearance publication failures refuse preview verification without forcing respawn. See LivePatch Stage 11. Native acceptance pending.


## Stage 13 — Volumetric particle graph proposals
MARKUP exports volume-particle-effect:PUBLICATION for eligible independent volume-material GPU graphs. Existing exact authenticated transaction with size=1 and optical tint/opacity. Inline and detached HDR depth paths; capture refused on edited draw failure. Graph pool source routing still pending. See LivePatch Stage 12.


## Stage 14 — Graph GPU-owned procedural source proposals
MARKUP exports eligible graph GPU sources as gpu-effect:PUBLICATION with sizeFixed=true, particleCountKnown=false. Exact source identity, 16 non-neutral overrides per group, draw-only tint/opacity and prepared replay on pause. CPU-owned allocation and expanded/custom material paths excluded. See LivePatch Stage 13; native acceptance pending.


## Stage 15 — CPU-owned procedural graph pool proposals
Existing graph source gpu-effect:PUBLICATION now covers CPU-owned compact procedural GPU groups as well as GPU-owned ones. Same sizeFixed=true and unknown exact count. Checked source-token tail avoids new compute bindings and preserves batching. See LivePatch Stage 14. Expanded/custom materials pending; native acceptance pending.


## Stage 16 — Expanded and generated graph material proposals
Existing graph source gpu-effect:PUBLICATION now covers eligible expanded billboard and generated particle material groups, with sizeFixed=true. Independent final material color multiplier and preserved graph channels. Explicit sceneGpuMaterial opt-in. See LivePatch Stage 15; native acceptance pending.


## Stage 17 — Coupled gas/particle proposals
MARKUP volume-effect:PUBLICATION now identifies eligible coupled pairs using a single optical appearance revision for both render contributions. Same authenticated paused preview/accept/rollback and size=1; both contributions must draw before verified capture. No changes to coupling physics. See LivePatch Stage 16. Native acceptance pending.


## Stage 18 — Graph pool emission proposals
MARKUP exports emission-effect:PUBLICATION with exact emission version and absolute rate/lifetime/speed. Existing authenticated Effect transaction; only future births change. Current paused screenshot remains unchanged by design. Accept/resume to observe new births; rollback preserves the scheduler and current particles. Full graph migration pending. See LivePatch Stage 17.


## Stage 19 — Scheduler-native spawn proposals
MARKUP exports spawn-effect:PUBLICATION for active dedicated GPU/CPU twin automatic schedulers and shared arena sources. Exact version and five bounded future-birth fields, particle units distinct from graph bursts. Same pause/rollback contract; no scheduler reset or simulation advance in preview. See LivePatch Stage 18.


## Stage 20 — Version-isolated particle VM migration proposals
MARKUP exports program-effect:PUBLICATION with bounded validated Spawn/Update program and source revision. One private host-owned successor group per eligible source, old particles keep original VM, only future births use new program. Existing pause lease and reversible preview before births. See LivePatch Stage 19; native acceptance pending.


## Stage 21 — Multi-generation VM program proposals
Existing program-effect now accepts repeated compatible CPU/GPU-owned migrations, up to four retained private generations per source. Only current receives births; prior generations drain with exact host ownership or validated GPU empty proof. Pre-normal-frame rollback restores previous route. See LivePatch Stage 20. Native acceptance pending.


## Stage 22 — Cross-generation optical proposals
A single authenticated gpu-effect source appearance applies to original/current/prior program generations, including successors born after the change. All groups preflight before publication and must acknowledge the same paused draw invocation or an accepted empty stream. Compatible migration may preserve an accepted optical override. See LivePatch Stage 21; native acceptance pending.


## Stage 23 — Compatible graph migration proposals
MARKUP exports graph-effect:PUBLICATION for eligible authored sources, complete graph/overrides plus currentProgram and graphIsBase. Same authenticated bounded transaction; compile candidate and migrate compatible schema before allocating a private generation. Existing instances keep their prior compiled graph and state. No external resource IO, new data providers or unsupported GPU modules. See LivePatch Stage 22; native acceptance pending.


## Stage 24 — Runtime curve expressions in compatible effect migration
Existing program-effect/graph-effect targets can author 2..8-key scalar curve expressions in Particle VM, with normalized age default or explicit scalar t. Identical CPU/MSL/GLSL interpolation contract, existing bytecode limits and immutable per-generation programs. No new transport kind or resource IO. See LivePatch Stage 23. Native acceptance pending.


## Stage 25 — Legacy deterministic GPU curves
Compatible graph-effect candidates may include deterministic sizeOverLife, color and drag curves. CPU-compatible LUT and drag sampling, immutable per generation, existing validation and paused rollback. Random/emitter-time birth curves remain unsupported. See LivePatch Stage 24; native acceptance pending.


## Stage 26 — PRISMA scalar/RGB proposals
MARKUP exports primary-camera resident encoded post effects with exact publication/version, effect ID and allowed values. Existing authenticated PresentationSettings transaction, bounded partial values, sparse camera-volume overlay, encoded-pass preview/rollback gate. No resource or temporal policy changes. See LivePatch Stage 25; native acceptance pending.


## Stage 27 — HDR output proposals
MARKUP exports prisma-output:PUBLICATION with manual availability, toneMapping and exposure values from encoded HDR view. Existing authenticated transaction, shared revision, sparse rollback and HDR/exposure receipt. See LivePatch Stage 26. HDR format switching and graph migration pending.


## Stage 28 — HDR format proposals
MARKUP exports prisma-hdr:PUBLICATION for eligible fixed-size primary views. Same authenticated transaction with on/off/auto, alternate scene-color preparation, existing resource fences, strict format/size/pass receipt and inherited-mode rollback. See LivePatch Stage 27. Native acceptance pending.


## Stage 29 — PRISMA post graph proposals
MARKUP exports prisma-graph:PUBLICATION when the primary view encoded an authored postfx Shader Graph effect or every pass of its frame compositor. The agent proposes {publication,version,shaderGraph} or {publication,version,compositor} (≤64 KiB) as Kind PresentationSettings through the same authenticated transaction. The device compiles with the existing graph and compositor compilers, preflights pipelines before publication and verifies the exact graph/compositor encodes on the next same-view resolve; rollback restores inheritance. No new texture paths or camera dependencies. See LivePatch Stage 29. Native acceptance pending.


## Stage 30 — carry-over records and history thread
Same store/session: accepted live patch → project patch (files + diff) → applied commit → carried-over build. MCP: livepatch_record_project_patch, livepatch_get_project_patch, livepatch_mark_project_patch, markup_history. Stage 34: tools/agent_bridge/native_module.py generates the C++ module and its project patch bundle; tools/agent_bridge/carry_over.py applies an accepted bundle on a livepatch/<patch> branch, builds/tests and reports applied or carried_over. Gameplay Lua, binaries and path escapes are refused as project patches; rollback leaves none. The MARKUP history thread reads markup_history. See LivePatch Stage 30.

LivePatch Stage 31 adds proposal kind `Object` (authoritative object edits of a local paused Debug session: field set, spawn, remove; recorded as a replayable system command; exact snapshot rollback). Build payloads with tools/agent_bridge/pack_object.py. Hosted/network sessions refuse. See docs/livepatch.md Stage 31.

LivePatch Stage 32 adds proposal kinds `Model` and `Sound` (LPMDL1 / LPSND1 packets from tools/agent_bridge/pack_asset.py; bytes only, validated by the engine importers on the device, published through the existing view hot-reload and audio owners, rollback to the previous asset). See docs/livepatch.md Stage 32.

LivePatch Stage 33 adds proposal kind `Logic` (live data reload of a registered simulation owner: `rules` tuning, `native:<id>` module config; recorded as replayable player-0 chunk commands; exact snapshot rollback). Build payloads with tools/agent_bridge/pack_logic.py. Hosted/network sessions refuse. See docs/livepatch.md Stage 33.

LivePatch Stage 36 (devices that never load code): `livepatch_propose` takes `options` (`["preview","relaunch"]`, Logic only). The options travel with the proposal and are covered by its MAC as a last line `options:preview,relaunch` (the message is unchanged without options). The device receipt names the owner's choice (`option`): `preview` (the data equivalent was checked through the normal transaction; never the persisted form) or `relaunch` (status `relaunch`, only after the device uploaded its LPRLN1 relaunch bundle to `/v1/relaunch`: bounded, device token, bound to the proposal's patch, build, project and tick). Agent tools: `livepatch_get_relaunch` (status, tick, source build, optional bundle bytes) and `livepatch_mark_relaunch` (`built` with the build id, then `restored` with the rebuilt build's parity report). A relaunch-chosen patch may record its C++ project patch like an accepted one. Helper: tools/agent_bridge/relaunch.py (inspect, fetch, android-deploy, report). See docs/livepatch.md Stage 36.

Stage 36b: `/v1/local-patch` (device records a MARKUP-authored patch, origin `local`), `/v1/patch-state` and MCP `livepatch_patch_state` (result, options/choice, carry-over state and build, Logic apply state with parity). See docs/livepatch.md Stage 36b.
