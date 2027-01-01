# fledge-media — the player in a headset

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-sound-control.md.

- `xr_sim.fdg`: what the server allows: steps and turns of the rig, reach, holding, throwing, jumps. For both numbers of the simulation.
- `xr_rig.fdg`: a frame of the player: recentred poses, sticks, the dark edge, held things, the speed of a throw, the arc of a jump.
- `xr_panel.fdg`: panels of the interface: ray and finger, what the pointer does, matrices of panel and laser. `xr_pose.fdg`: poses and turns.
- `engine/xr/XrRig.cpp`, `XrGrab.cpp`, `XrTeleport.cpp`, `XrWorldUi.cpp`, `XrPanelView.cpp` (new, in `nemi_engine`) keep what needs entities and
  callbacks of the game. The headers have the same types and functions.

Checks: `tests/fledge/xr_player.cpp` has the digest of the old C++ for the ticks and events, and sums of the poses. Old and new are the same with
gcc 13 and clang.

Results: the integrated build passed 43 of 44 tests of sound, speech, input, haptics and headsets. The 44th was `fledge_xr_player`: its own
generator had an overflow of `int` that gcc -O3 treated another way, in the old C++ too. After the fix old and new give the same digest with -O2 and -O3.

Faster in the same stage (the rule: nothing slower than the old C++): input files are read without keeping places of faults and once more only after a
fault, and are written as one row of pieces; ready layouts and the usual haptics are made once; BLAKE2b reads whole words and uses no lists for each call.
With the Fledge commit about `encoding` (whole words in one step) BLAKE2b takes 1.1 times the time of Monocypher instead of 1.6 with gcc.
Same answers on 60 000 random input files and 2 000 rounds of haptics.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly, real headsets, `demos/xr-room`.

Next: `ArSession.h`, `ArNativeMapping.h`, `WebXrProtocol.h`, `XrTools.h`, `XrHaptics.h`, then `engine/platform`.
