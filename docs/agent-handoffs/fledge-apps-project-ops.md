# Fledge, apps: stage 67, files of a game, campaign, territory, tools

- `apps/editor/fledge/project_ops.fdg` holds ten operations: `game_file_read`, `game_file_write`, `territory_paint`, `build_estimate`,
  `ui_contract`, `campaign_get`, `campaign_set`, `campaign_run`, `toolchain_check`, `toolchain_install`. `CampaignOps.cpp` and
  `ToolchainOps.{cpp,h}` are gone.
- `DataOps.cpp` is the host now: paths that stay in the folder of the game, the size report, one mission of a campaign. `campaign_run` asks for
  one mission after another and carries the army on.
- New steps of `ops.fdg`: `write` (a text file of the project), `map_part` (a key of the open map, one step to undo), `with_text`. A large text
  parameter stays with the host: `"bytes:NAME"` in `needs` gives it as bytes, `"held:NAME"` leaves it there, and a step names it with `from`.
- `fault` of `engine/fledge/game_data.fdg` checks a document without a tree.

Compared outside of the tree with the C++ from before on copies of one game: 9500 random calls with bad paths, links, scripts, documents and
maps, 95 runs of campaigns and 24 calls of `nemibuild` give the same answers, refusals, files, map and notes.

Times: writing 1 MB of JSON 3.6 ms (8.7 before), reading it 2.2 ms (2.4 before). A small call takes 0.01 to 0.07 ms more than before, most in
`ui_contract` (0.12 and 0.05), because its long answer goes through JSON text.

`tests/fledge/editor_ops.cpp` checks the steps of these operations; built by hand, it passes.

Not run: the full build, the Studio application, Windows, macOS.
