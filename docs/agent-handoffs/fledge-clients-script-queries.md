# fledge-clients, stage 6: commands, drawing, module data and queries for view scripts

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- View scripts in Fledge can now give commands of the rules (`view.send`), draw triangles over the frame (`view.draw`), find where a unit is
  on the screen (`view.position`, `view.to_screen`), read what a native module shows (`native.fdg`) and ask about units, resources and
  the tick (`game.unit`, `game.resource`, `game.tick`).
- `examples/native/universal_ai_gather/scripts/view/community.lua` is `community.fdg` now.

Results (Linux container, x64, GCC, Release):

- `community`: 200 frames of random module data, with parts missing and the links switched, ask the same of the host as the Lua, drawn corners
  to the bit. A frame takes 11-14 microseconds, before 26-34. The other scripts are as before.
- The memory of `community` grows by about 14 bytes a frame, as that of the scripts before.
- `fledge_view_scripts` has this script on given module data, and `tests/fledge/view_queries` for the new functions.

NOT RUN: WebAssembly, MSVC and MinGW, macOS, iOS, Android, the whole CTest suite, the example with its own module on a screen.

Next: the Lua of the game UI (`engine/assets/ui/lib`). The player of Bunker Wars gets no more work of its own (decision of the owner); its old
faults stay as they are.
