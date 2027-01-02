# Interpreter headless is built without the sources for Lua projects (stage 147)

2027-01-02, branch `feature/aiv600_fledge_engine`, on top of `b180e154b4` of 6.0.0 (merge `3c3746aeb0`). Plan: [stage 147](fledge-apps-interpreter-sources.md). Fledge `7e23e18aa9`.

## What changed

- `tools/fledge/build_battle.py`: with `--interpreter` the staged tree has neither the readers of Lua projects (`LEGACY`: `required_files`, `game/headless_twins`, `game/income_twin`, `game/lua_tokens`, `game/project_hooks`, `game/twin_tick`, `game/wizard_data`) nor any module that imports one of them. 44 modules stay out, 2240 go in. Five modules are needed in both builds (`LEGACY_USERS`: `battle_project`, `headless_cli`, `headless_rules`, `twin_hook`, `wizard_binding`). Their staged copies lose only the `use` lines of readers, because Fledge resolves imports before it drops branches by feature. The `game` directory of the stage is a real directory there, so nothing is written through a link into the checkout. A list that no longer fits the sources is an error. All other builds stage the same files as before.
- `headless_rules.fdg`, `battle_project.fdg`, `twin_hook.fdg`: what only serves Lua projects is in `if !feature("interpreter")`. `twin_hook.Binding` keeps the state of an old overlay in `old: Overlay`, which is empty in interpreter builds. `native.fdg` asks `twin_hook.errors` and no longer reads the fields.
- `game/voxel_server.fdg`: the dedicated voxel server did not compile before this stage (FDG0012 at `cell_loads._start`, also on `b180e154b4`): its file reader captured the whole host with the sockets. It now captures the reader and the folder.
- `apps/headless/fledge/Runtime.cmake`: the C compiler now gets what `fledge build --release` gives it (`-fwrapv -ffp-contract=off -fno-strict-aliasing` and the two for numbers). It got only `-w`. With `-O3` GCC took the overflows of `unchecked` for impossible: a runner refused to load a save with a live Fledge edit ("state checksum mismatch after loading"). This was so before this stage: the C of `3c3746aeb0` fails with `-O3` and not with `-O0`. All standalone programs (headless, servers, kits) use this function.
- New test `tests/tools/fledge_interpreter_sources.py`, CTest `fledge_interpreter_sources`. `nemi_game_fdg` was generated again.

Builds without the interpreter and the C++ fallback still read Lua projects. Nothing was removed from them.

## Checks

Linux x86_64, GCC 13, Release, deterministic. "Before" is a runner built from `3c3746aeb0` with the same options.

- Generated `program.c`: before 220,923,071 bytes with functions of `project_hooks`, `twin_syntax`, `twin_tick` and `wizard_data`, now 214,229,951 without any. Runner: 66,705,024 to 66,030,264 bytes, with the flags below. The new test fails on the C from before, as it should.
- 32/32 opening checksums, 30/30 templates through all three restore paths, `fledge_interpreter_rules.py --templates` (without `--before`: that needs a runner older than stage 146).
- 60 s matches with one seed, before and now: same exit code, checksum log, recording and save, byte by byte, in Boss Arena, Perk Arena, Scripted, Extraction, Skirmish and Metaltide.
- CPU time of whole processes, 60 alternating pairs of 60 s matches, median before and now in ms: Scripted 108.3/114.3, Racing 100.8/100.6, Skirmish 81.7/79.6, Perk Arena 58.7/59.7, FPS Arena 84.9/76.2. The least times: 83.2/80.1, 94.0/92.9, 74.2/73.9, 51.9/52.0, 61.1/63.9. Two copies of one runner differ by 2 % in the same test, so there is no slowdown.
- All 76 module suites that reach the changed modules, and `voxel_server`. `fledge_parity_isolation.py`, `fledge_project_interpreter.py`, `fledge_interpreted_commands.py`, `fledge_interpreted_twins.py --library`, `fledge_network_rules.py`, `fledge_headless_map_rules.py`, `fledge_headless_ai_staging.py` passed. `fledge_server_staging.py` passed for all but the voxel server, which passes in both numeric modes since its repair.
- A runner with the C extension `pulse.c` (`NEMI_FLEDGE_SCRIPT_BINDINGS`): its C has no reader either. `fledge_interpreted_live.py` (live replacement, splitting, restore, load and replay without sources, refusals) failed before the flags and passes now. `fledge_interpreted_twins.py --pulse` passes.
- CTest of the interpreter build: 27 of 29 passed. `fledge_wizard_auto` and `fledge_headless_catalog_auto` reached a limit of 300 s on 4 busy cores and were started again with more time. The result belongs to the next handoff.

NOT RUN: macOS, Windows, a float interpreter runner, the interpreter kit, the client, C++ provider `pulse.cpp` in a runner, frames (nothing visible changed).

`python3 tools/fledge/progress.py`: 31.7 % moved, 60.2 % written. This stage takes Lua support written in Fledge out of a build, so the count of C++ and Lua lines does not move.

## Next

The other native paths: builds without the interpreter still need the Lua readers for projects that are not converted. Follow the [main handoff](fledge-port-for-codex-2026-12-29.md) and the [switch map](fledge-switch-map.md).
