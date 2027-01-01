# fledge-apps, stage 27: texts and pictures of the tools

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-asset-links.md, target `6.0.0`.

- `apps/editor/fledge/agent_settings.fdg` (`AgentSettings.h`): the entry of the engine's MCP server in JSON and TOML settings of AI
  clients. `McpInstall.cpp` keeps the files and the commands. 1800000 answers on random and broken settings: 0 differences.
- `pictures.shrunk`: pictures that a game package makes smaller (`tools/nemibuild/FileRules.cpp`). It rounds exactly now, see
  "Differences" in docs/fledge/apps.md.

Before and now (Linux container, GCC, -O3, while the machine was building):

| Part | C++ before | Fledge |
|---|---|---|
| Entry in settings of 1.9 MB | 1.85 ms | 1.71 ms |
| Entry in settings of 236 bytes | 0.44 us | 0.47 us |
| Picture of 2048 x 2048 to a half, a third, a quarter | 22-28; 13-17; 10.2 ms | 19-24; 16; 10.6 ms |

Checks: tests/fledge/agent_settings.cpp and `fledge test` of both files pass.

Next step: other tools of tools/nemibuild and the operations of the editor.
