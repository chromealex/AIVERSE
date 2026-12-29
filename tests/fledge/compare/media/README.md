# Comparing media with the old C++

Programs that the port of audio, video, network, input and platforms used to compare the old C++ with the new code. Nothing builds or runs them by itself.
Set `REPO` (this repository), `FLEDGE` (the compiler), `FLEDGE_REPO` (its sources) and `WORK` (an empty folder). The paths in the scripts were made
variables when they came here; the scripts have NOT run since, and some want files that they made in an earlier run.

- `old_side/`: programs that ran the old C++ and wrote the lines kept beside the tests in Fledge: `snd_*` (sound engine, speech, neural voices, sounds
  of bodies), `nav_*` (ways, caves), `caves_walk`, `water_*`. The C++ to build them with is that of the commit before the handoff of the part.
- `compare/`: windows, cameras and pads under Xvfb and Wine with played devices (`shim.c`, `gshim.c`).
- `apple/`: codecs, camera and TLS of Apple against played system libraries on Linux.
- `waiting/`: tries at faster code that wait for a newer compiler or for the last stage (`guards.py`, `net_message.fdg`, `video_play.fdg`, `blake.fdg`,
  `sealing.fdg`, `cs_four.fdg`, `mixer/`), and older forms of the server, replicas and connections with their comparing programs.
  `fledge_light_calls.patch`: three commits for the compiler (cheaper calls into libraries) on its main of 2026-12-28, in no pull request; they
  conflict with the newer main.
- `tools/`: `check.sh NAME` (format and types of a module), `module.sh NAME` (its own tests), `mt.sh NAME`, `st.sh NAME` (a test file of `modules` or
  `system` in a gathered folder), `twice.sh` (exports named twice), `syn.py`, `syn1.sh` (syntax of C++ files with the flags of a compile database).

C and C++ files have `.txt` behind their names here, so that no check takes them for sources of the engine. Take it off before use:

    find . -name '*.txt' | grep -E '\.(c|cpp|h)\.txt$' | while read f; do mv "$f" "${f%.txt}"; done
