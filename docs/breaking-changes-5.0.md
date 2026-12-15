# Breaking changes in 5.0

5.0 breaks compatibility once (plan: [release-5.0-plan.md](release-5.0-plan.md), rules:
[api-versioning.md](api-versioning.md)). This list grows with every 5.0 stage; each line says what to do. Run
`aiversebuild --project <dir> --migrate --dry-run` first: it lists the automatic edits for your project.

| Change | What to do | Automatic | Stage |
|---|---|---|---|
| Project file `"format"` is the API major: 5 (was 1) | run `aiversebuild --migrate` (or MCP `project_migrate`) | yes | P0 |
| Old map or rules block `royale`, nested `actor.royale` and `actor.mode` value `battleRoyale` | use `lastStanding` | yes | Migration available. Runtime alias removal still pending. |
| Removed CMake aliases `aiverse_fps`, `AIVERSE::fps`, `AIVERSE::fps_bots`, `AIVERSE::lib_battle_royale` | use the [current target names](api-versioning.md#project-migration) | yes for literal links | L1 |
| Removed Vulkan pass overrides `AIVERSE_VK_DEPS` and `AIVERSE_VK_DEPTH_STORE` | remove overrides from launch scripts. Passes keep wide dependencies and depth write-back. | no | L1 |
| MCP `serverInfo.version` is the engine version (was a fixed `0.2.0`); `serverInfo.apiVersion` added | read `apiVersion` for compatibility checks | — | P0 |
| 4.x saves and replays do not load | finish or drop them before switching; no converter | no | E1-E9 (save version owned by the ECS migration) |
| Native modules and Lua work through components and world queries (API v2) | port modules by the 5.0 migration guide | partly | E4 (`ecs/native-lua-api-v2`) |
| Project InputFlow contexts `FPS` and `RTS.*` | preview [canonical context names](api-versioning.md#project-migration) | yes for v1 assets and profiles under `input/` | L2. External profiles retain loader compatibility. |
| Rules `"topDown"`, A/B flags, non-InputFlow input fallbacks, `engine/experiments` | renamed / removed by `legacy-removal-5`; `--migrate` gets a step per renamed key | yes (per step) | P4 |
| ImGui editor `apps/editor` removed (HTML5 Studio only) | use Studio | — | `studio/imgui-editor-removal` |
