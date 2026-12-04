# AIVERSE Agent Bridge

Universal development feedback and patch-proposal mailbox for packaged Debug games and AI agents. No model-provider-specific game code. MARKUP supplies captured evidence; LivePatch remains the only local publication/rollback authority. Agent Bridge does not execute received content, edit source files, start an AI turn, approve a patch or resume the simulation.

## Stage 1 implemented source

- tools/agent_bridge/store.py: private SQLite mailbox, operator-created development sessions bound to build SHA and project hash, separate random agent/device bearer credentials stored as SHA-256 digests, expiry/revocation, session/role checks on every operation, immutable feedback frame identity and idempotent IDs, paired original/annotated PNG bytes and bounded task text. PNG extent/header checks only, not a full decoder. Per-session and global logical payload quotas; expired/revoked sessions can be purged by the operator. SQLite disk/WAL space and backups need their own operational limits and deletion policy.
- tools/agent_bridge/server.py: official MCP Python SDK adapter, local stdio or loopback Streamable HTTP with scoped bearer verification. HTTP deployment requires an explicitly configured real HTTPS endpoint and issuer, trusted TLS proxy or private supported tunnel, DNS/Origin/Host restrictions, request/rate limits and a reviewed operational auth setup. Fixed bearer credentials are a private development bootstrap; no OAuth login, token issuance endpoint or provider account linking implemented. Do not expose the prototype to the public internet until deployment/security acceptance.
- tools/agent_bridge/package_plugin.py: generate portable Agent Plugins manifest, MCP configuration and a feedback workflow skill for a supplied HTTPS /mcp URL. No credentials in the package, no published plugin or invented live URL.
- Local operator import-bundle reads the existing MARKUP task.txt, original.png and marked.png. The operator supplies frame epoch, serial, tick, patch revision and id from the genuine capture. It is not a native phone uploader. No device-facing C++ or build pairing integration yet.

## Tool contract

Agent credential (one paired session only): bridge_session, markup_list_feedback, markup_get_feedback, markup_get_screenshot, livepatch_propose, livepatch_list_results. Screenshot uses MCP image content; platform-specific display/image limits require acceptance. Device credential: bridge_session, device_submit_feedback, livepatch_list_results, device_get_patch, device_report_patch. Every role check is enforced by the store, not merely by a prompt. No administrative MCP tool. Do not hand device credentials to a chat.

Patch proposals are typed, bounded payloads linked to stored feedback; envelope build/project/session/epoch/tick/baseRevision and SHA-256 are formed by the server, not trusted as arbitrary agent inputs. These are unsigned proposals. A digest is not a signature. The device must independently verify a trusted authenticated delivery/envelope and current scope, prepare a supported owner adapter, and obtain local approval. Do not treat a queued proposal or a device-reported receipt as proven execution. Only the device can record terminal outcomes; conflicting duplicate receipts are rejected. No executable module kind, remote shell or arbitrary filesystem path target.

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

## Verification

python3 tests/agent_bridge/test_store.py

Fixture covers role and session isolation, persistence, duplicate IDs, patch envelope/digest and receipt transitions, revocation/purge and credential-free package generation. Tests not run on this branch. SDK tools/list/call, real HTTP/TLS/authorization, actual chat installation, native device feedback and LivePatch integration remain unverified. No readiness or publication claim.
