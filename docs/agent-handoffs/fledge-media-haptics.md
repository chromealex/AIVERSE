# fledge-media — haptics

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-mixer.md.

- `haptics.fdg`: effects over time, motors, steps for a phone, levels and pauses of rules, the mix of 16 effects and the held levels, what the
  pads and the phone get in a frame, events of vehicles, contacts, earthquakes and of the player's body.
- `haptics_file.fdg`: `haptics` of game.json and the wishes of a player, read with the same messages and written; the effects that every game has.
- C++ that stays: the interface in `HapticsData.h`, `HapticSources.h` (templates over the types of others) and `Haptics.h`, rows and names in
  `HapticsData.cpp`, and the devices in `engine/platform/haptics/`, which call the system.

Checks: 2 000 random cases (files with mistakes, rules, 200 frames of the mix and of the device system, vehicles) give the same text from the old
and the new code, with gcc 13 and clang. `tests/fledge/haptics.cpp` has the digest of the old C++; powers are not in it, they differ between C libraries.

CTest on Linux (gcc): `fledge_haptics`, `haptics`, `xr_haptics`, `haptics_mcp` passed.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly, the whole suite, a real pad or phone.

Found in the Fledge compiler of `generated/VERSION`: it stops with "stores were compiled without the arena" when a function clears a list in a field
of its parameter and pushes made structs to it in a loop. The compiler of today's main branch has no such fault. The code here goes around it.

Next: `EnhancedInputCore.h` (actions, triggers, chords) as `input_flow.fdg`, then its files, then `AudioEngine.cpp`.
