# Agent Bridge end to end: run it on your computer, Send to Agent, device acceptance (2026-12-05)

Branch `feature/bridge-e2e-dec05` (from origin/main, with origin/feature/livepatch-dec05 and the MARKUP tip merged; origin/main with MARKUP 5A-8A merged at 15d9524832, MARKUP 9A tip at 4e03129bb4).

## Stage commits

| SHA | What |
|---|---|
| f1cf6f7c34 | merge livepatch-dec05 (conflicts in MarkupDebugHost.h/main.cpp: kept the 5A edit schema and the 36 relaunch bundle; resolveProposal forwards the receipt option) |
| 8032cd6efd | stage 1: run_bridge.py, gateway.py, start-bridge launchers, short pairing codes, agent note, markup_wait_feedback, --token-file, aiversebuild --bridge-ca/--markup, MCP build_start markup, DeviceClient hints/origin, MARKUP Send to Agent primary, e2e driver, test_gateway.py, e2e_agent.py |
| 0372985f3d | Android logcat redacts secret env values; e2e origin override (USB fallback); request lines kept with --quiet |
| 62bb005f77 | docs EN (agent-bridge.md "Run it on your computer", markup.md), RU (docs/ru/agent-bridge.md), skill aiverse-markup-bridge, MARKUP question in aiverse-release-build / aiverse-publish-builds, catalog regenerated, manifest, roadmap |
| 15d9524832, 4e03129bb4 | merges of origin/main and origin/feature/markup-dec05 (docs/markup.md: both sections kept) |
| 9245102e18 | merge origin/main with LivePatch 36/36b: store/server/DeviceClient/MarkupDebugHost keep both sides (36b local-patch records + bridge e2e); LivePatch docs, manifest and tests/livepatch/logic_patch.cpp from main |

## What exists now

- `tools/agent_bridge/run_bridge.py start --project <game>`: bridge home (`~/.aiverse/agent-bridge` or `AIVERSE_BRIDGE_HOME`, owner-only), local CA + server certificate for the LAN address (re-issued when the address changes; `cryptography` or `openssl`), session bound to the engine commit and the SHA-256 of game.json, TLS gateway (gateway.py: device routes of device_http.py in process, 16 connections, 40 requests/10 s per client, per-route body caps, 5/20 failed pairings per 5 min, 10 s handshake), `mcp.json` for a stdio MCP agent with a private token file (re-read per call), `build.json` profile for `aiversebuild --markup`, optional `--wake claude|"<cmd>"`. Subcommands `pair`, `build-args`, `status`. One-click: `start-bridge.command` (macOS, keeps the Mac awake with caffeinate), `start-bridge.sh` (Linux, systemd-inhibit), `start-bridge.cmd` (Windows).
- Store/MCP: 8-character pairing codes (`XXXX-XXXX`, legacy 32-hex still redeemable), `note` on proposals (display only, not in the MAC), `markup_wait_feedback` long poll.
- aiversebuild `--bridge-ca` writes `app/src/debug/res/{raw,xml}` and a debug-manifest `networkSecurityConfig` with `debug-overrides` (Debug variant only; Release has nothing). `--markup` = Debug + the bridge profile; refused for Release. MCP `build_start {markup:true}`.
- Device: DeviceClient accepts short codes, editable bridge address before pairing, hints for unreachable / certificate / pairing / rate limit / expired session, agent note; MARKUP shows Send to Agent as the primary full-width button, Copy/Save under "More", auto-downloads a queued proposal (never applies), shows note + Preview/Accept/Rollback/Reject inline. Opt-in acceptance driver `AIVERSE_MARKUP_E2E=1`.

## Agent wake-up: what works

- Works: the bridge runs a local command on new feedback (`--wake claude` runs `claude -p ... --mcp-config mcp.json --allowedTools mcp__aiverse-bridge` on the bridge computer; needs the Claude Code CLI installed and signed in there). Verified on loopback with a command hook (test_gateway) and, on the device run, with `e2e_agent.py` as the wake command.
- Works for an agent already running: `markup_wait_feedback` (MCP long poll, cursor).
- Does not work: pushing into an open chat; a Claude scheduled task (cloud session) cannot reach a LAN bridge. A scheduled task with the computer attached runs its shell in a VM whose network goes through an allowlisted proxy and cannot reach the host's localhost; sharing the SQLite store through a mounted folder is not safe. A remote HTTPS host (origin is configurable) is the path for cloud agents later.

## Evidence

- Cloud container, mcp 2.2.0 venv: `python tests/agent_bridge/test_gateway.py` 5/5 OK (TLS pinned CA, untrusted CA refused, health, 413, short code, single use, wake hook, scripted MCP agent: wait/list/get/screenshot/propose with note, device fetch + MAC check + receipt accepted, pairing attempt limit 429). System python3: 5/5 OK. `test_store.py` 6/6, `test_device_http.py` 2/2 OK.
- After the 9245102e18 merge: `python3 -m pytest -q tests/agent_bridge` 37 passed (MCP SDK installed); `catalog.py check` 314 skills OK; manifest 0 errors; layers OK.
- Syntax-only: `g++ -fsyntax-only` of MarkupDebugHost.h (bridge on), apps/client/main.cpp (bridge on) and tools/aiversebuild/main.cpp: no errors. No full build in the container (owner rule).
- `tools/skills/catalog.py check`: 312 skills OK; `check_layers.py` OK; `check_feature.py docs/features/aiverse-agent-bridge.json`: 0 errors.
- Device (Galaxy A05s): first job run (09-bridge-e2e-a05s) was killed by a Mac reboot during gradle assembleDebug. Re-queued as 09-bridge-e2e-a05s-v2 (phone batch, after the A05s Vulkan bisect). NOT RUN yet; the branch is squashed to main before the device result by owner decision, device verification follows.

## Next

1. Device run of 09-bridge-e2e-a05s-v2 (pair -> mark -> Send to Agent -> wake -> MCP list/get -> Material proposal -> preview -> accept -> receipt; screenshots).
2. Studio: Build window "MARKUP" checkbox and a bridge start/stop panel (Studio contract), QR pairing (optional), desktop CA trust helper.
