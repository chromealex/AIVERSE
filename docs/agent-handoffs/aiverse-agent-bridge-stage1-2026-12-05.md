# Agent Bridge Stage 1 — shared MCP mailbox and private plugin scaffold

Branch feature/aiverse-agent-bridge, based on LivePatch 06d197a882daed81625e7693b0cf593ead6de4c0. No main merge.
Roadmap 836b66d9dd4b7213577ee6f856ddf5a5fa153882, feature manifest e07748f30454a816199c26ddd5f8b5e7f91f47b7, policy fc3d3112efd5b73376ff450eeda6c0c5e395d708.
Store 98ef5bc0c4bb1a0d3033df0e4f3cd0f29604d48e, quota and expiry 2f0c74166183b916759ed0ae88614178d3903c18.
MCP server 1b22d00ffeab21f19a5269a69953f2cfaff5ebc0, SDK pin a12dab72dd98985828b9ee3e7739e84ab8a81b41, purge CLI 7b45bb5e3e10aab6e3ec2ed787de4c9a55839aad, local bundle import 2661a53c47d37291ece2cb07b33ea2b73cec5907.
Plugin generator 58afdcc716f076a72a557520f574e0f0be88ac8d, fixture 7d16e1d925da437b0e6f348da9b682bc8dbb96c9, docs bdf55b9f69fe029ff5ec3a5f463f756b7369a6b1, manifest b63847e215d35f6e930c8ee7dbb55240b62f49c0.

Implemented provider-independent SQLite feedback and typed patch-proposal mailbox with scoped random bearer tokens, expiry/revocation, immutable feedback identity and two PNG attachments, bounded payloads, duplicate ID/receipt checks, agent/device role isolation. Separate MCP host using pinned official SDK; stdio and loopback HTTP source adapters. Portable private Agent Plugins package generated from a real configured endpoint, no credentials. Operator import-bundle is a local manual path for existing MARKUP export. Patch envelope/digest are unsigned proposals, not verified or applied game mutations. No remote shell, native code, automatic acceptance or arbitrary chat message injection.

Changed: tools/agent_bridge/{store.py,server.py,requirements.txt,package_plugin.py}, tests/agent_bridge/test_store.py, docs/{agent-bridge.md,features/aiverse-agent-bridge.json,devlog/systems.json,agents/feature-policy.json}.

Tests NOT RUN. Attempted git ls-remote in isolated execution container; DNS cannot resolve github.com. GitHub contents API commits succeeded. No SDK installation, Python fixture, dependency lock/catalog validation, live MCP registry, TLS/OAuth, chat install or device run. No server deployed, no public plugin registered. Review security and license before deployment.

Next: actual Debug device pairing and HTTPS client integrated with MARKUP Send to Agent; signed scoped patch verification and LivePatch owner transaction. Use short-lived pairing and explicit user consent, no embedded long-lived secrets. Add deployment auth/OAuth, rate/size and retention controls, event-driven active-agent adapter (ordinary chat requires a tool call), plugin installation and live acceptance in ChatGPT/Codex/Claude, local MCP clients and Android. Connect exact build/project/session identities from the packager, not guesses. Preserve one simulation authority and debug-only scope.
