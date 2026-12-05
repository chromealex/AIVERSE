# STRATA GPU delivery review • 2026-12-04

Release scope from main 211700c46472e46d05490609c39d9052c7059e8d,
including docs/agent-handoffs/strata-instanced-2026-12-04.md, indexed Vulkan
isolation and the original editor round trip. Verify the three stale roadmap
entries against the current tree. No change to the runtime or its defaults.
Vulkan mesh extensions and general mobile default enablement remain separate.

## 2026-12-04 • Accepted scope

Commit f57857fe64eef3ec70798b0607d854d2c829830e. Paths: docs/devlog/systems.json,
docs/features/{strata-metal-mesh,strata-two-pass-hiz,gpu-lod-crossfade}.json,
docs/evidence/strata-gpu-roadmap-20261204.* and this record.
On M3 Ultra both 15 x 16 grouped fade probes, sparse and ordered two-pass Hi-Z
and 35 mesh draws with and without tables passed Metal validation. No channel
differences between legacy, fine and coarse frames. Adreno 610 passed indexed
comparisons, both compaction modes, both grouping modes, Hi-Z on four levels
and 12/12 buffer frames. Editor and MCP passed save, mode edit and reopen with
422 cooked bytes. No ABI, fallback or data changes. Next run final compliance,
combined Mac and site checks after implementation at the user's request.
