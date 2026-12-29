# fledge-actors — stage 6: joints of imported people that follow others

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/world.md.

- `follow_rig.fdg`: helper joints that take a share of the turn of another one, jaw and eyes from the shapes of a face, which shapes move at all,
  parts of the hair apart from each other, cards of hair made wider.
- `MetaHumanAdapter.cpp` finds joints and materials by name and calls it.
- `tests/fledge/follow_rig.cpp`: 400 random skeletons, digests of the C++ (numbers rounded to 1/512, as they come from sines and roots).

Checked on Linux, gcc, Release, before the merge with the shared branch: the three digests of the C++, and ten tests in Fledge itself.
The merged tree was checked by syntax only; its full build and tests are run by the main port thread.

NOT RUN: people of a real import on a screen, Metal, WebAssembly, MSVC, macOS, iOS, Android, Studio, `check_feature.py`.
