# Project-local Fledge installation in AUTO
Apps, claude/project-thread-85kgdi.
Implementation 9717983c4e.


The native registry in engine/game/native/Build.cmake loads CMakeLists.txt.
An external game with only native/project_native.fdg now selects the
standalone runner. A second file, link, custom native override, scripts,
pack or hot reload excludes this path. Stale unbound builds fail closed.

tests/tools/fledge_headless_data.py passed. The first run failed to notice
a same-time CMakeLists addition. The test now separates timestamps for
reconfiguration and checks the independent build guard directly.
The first compile overlapped an incomplete Hook.seed edit. After the field
landed locally, the x86_64 float AUTO build of a separate Pulse project
without CMake or C++ matched native v1, 300 ticks efd84cfa247a8d6e,
including saves and replay checks. The final binding guard was tested
separately. Next check community hosting on Intel macOS.
