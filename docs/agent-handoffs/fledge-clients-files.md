# fledge-clients, stage 15: files of matches, a recorded way of the camera

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/match_file.fdg`: names of slots, the layout of `.avsave` and `.avreplay`. `apps/client/MatchFiles.h` keeps the disk and reads the record.
- `engine/fledge/pulse_route.fdg`: the lines of a PULSE file with a way of the camera, over the JSON reader in `plugin_text.fdg`.

Results (Linux container, x64, clang on both sides):

- 60 000 ways and 60 000 matches by chance, about half of them with faults: the same answers, texts of errors and bytes. `fledge_client_files` keeps
  the sums of 1500 and 4000 of them.
- 1801 points: 9.5 ms, 18 before. 60 MB of a match: written in 20-25 ms, 90 before; read in 70-80 ms as before.
- `fledge_client_files`, `nemi_pulse_route_test` and `nemi_pulse_match_test` pass in the full build, and `nemi_client` links.

Still C++ in `apps/client`: what sits on the ECS, the view, the renderer and `Json` of the engine. It waits for those.

NOT RUN: WebAssembly, MSVC and MinGW, macOS, iOS, Android, `nemi_tests` as a whole.
