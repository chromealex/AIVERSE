# ActorRunner CLI file errors and setup order

Branch `codex/nemi-planet-headless-physics`, base `777965c583`, change `04b58873eb`.
Latest shared progress.py reading was 31.3% switched and 58.4% written.

## Native order

`apps/headless/main.cpp` reads game.json before ordinary project dispatch.
`apps/headless/ActorRunner.h` reads the base project first, parses any explicit
map with `Json::parseFile`, rejects recording or generation, reads actor rules,
sets up GameCore and only then asks for the actor host. The actor loop ignores
the grid worker option. It checks restore and writes saves after stepping.

`engine/fledge/game/headless_json.fdg` shares the file reader from
`headless_playtest.fdg` with `headless_cli.fdg` and `headless_actor.fdg`.
Base project assets keep the separate actor project diagnostics. An override
without world-space data now goes through match setup before host rejection.
Valid arena and mixed maps still use the existing paths.

## Checks on macOS ARM64

- Compared a C++ reference from `257968fad3` and standalone Fledge headless,
  using the loose fixture from `tests/tools/fledge_headless_actor_content.py`
  without the streaming world, seed 1, 20 Hz, one second. Normalized only the
  elapsed milliseconds. Before the fix 11/17 cases matched. Missing files,
  malformed or empty JSON, empty objects and arrays, and a missing override
  combined with recording accounted for the six failures. After the fix all
  17 matched, including save failures, corrupt loads, unsupported modes,
  verification conflicts and optional output flags.
- Both executables exchanged tick-one saves in both directions for workers
  0, 1 and 4. All six archives matched byte for byte. Four verification ticks
  after loading led to the same tick-20 checksum `17287851311236580630`.
- Four additional cases matched for malformed or missing manifests,
  missing base map and valid grid-only override. The plain native binary lacks
  the income installer and reports it before host lookup if requested.
  Rechecked with income compiled into C++ and the matching Fledge registry,
  and separately without requesting income on either side.
- `python3 tools/fledge/module_tests.py headless_actor headless_cli headless_playtest_files`
  passed. The staged float run `fledge test --feature float --filter actor headless_actor_test.fdg`
  passed 11 tests. Binary checksum comparison used deterministic mode.

Next run the full integration gate on the merged tree. No C++ files or build
selection changed.
