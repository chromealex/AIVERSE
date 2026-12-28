# Fledge in the engine: clients

Code: `apps/client`, `apps/actor`, `games`, `examples` and their Lua. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| View scripts of games | `engine/fledge/scripts/{view,ui,game,sound}.fdg` (what a script can ask), host `engine/view/game/GameViewScriptFledge.inl` | Lua of view scripts, script by script |
| Scripts of `order-upgrade`, `client-command-controls`, `material-techniques`, `model-triplanar`, `voce-speech` and the test game `lua_lab` | `scripts/view/*.fdg` of each | `scripts/view/*.lua` |

## View scripts

How to write one: [scripting](../scripting.md#view-scripts-in-fledge).

- `tools/fledge/scripts.py` puts all scripts and the four modules into one program and compiles it to C: `engine/fledge/scripts/generated`,
  target `nemi_scripts`. It needs the compiler of `generated/VERSION`. Run it after a change of a script; `--check` tells whether it is due.
- `nemibuild` runs it for the scripts of a project and gives CMake the folder in `NEMI_SCRIPTS_DIR`. A demo of this repository needs no compiler.
- The game finds a script by a hash of its text. A text that was not compiled in is named in the log and does not run.
- `Host.h` lists the functions of the host once; `Host.c` calls them through a table, because on MSVC the scripts are a DLL.
- Several scripts and Lua scripts can run side by side. Without Lua scripts the match opens no Lua VM.

Not there yet: orders and commands (`view.send`), `state` and most `game.*` queries, drawing, `entity_fx`, animation, paint layers,
controls, progression, UI Lua (`ui/*.lua`), modules of a project's own, a changed script without a new build. Those scripts stay Lua.

## Measurements and differences

`fledge_view_scripts` plays each demo; with a folder of the old Lua as its second argument it compares every request of the
two and their time. Requests are the same. One frame, Linux x64, GCC, Release:

| Script | Fledge | Lua |
| --- | --- | --- |
| orders, controls (no work in a frame) | 13-16 ns | 13-18 ns |
| distance | 37-47 ns | 416-511 ns |
| gallery | 32-40 ns | 48-59 ns |
| speech, while it speaks | 1.3 us | 7.8 us |

- Numbers that `speech` shows with two decimals round a tie up; Lua rounded it to even.
- A script has no budget of instructions: a loop without an end stops the game. Lua stopped the script.
- The memory of a script grows by about 13 bytes a frame, 3 MB in an hour at 60 frames, and is freed at the end of the match.
