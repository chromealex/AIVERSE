# Verified local Income selection

Plan 0fd3acc5a2, source 961518133e. In apps/headless/fledge/Default.cmake
the shipped Income.cpp and registration can now accompany the exact
examples/native/income.twin.fdg, with or without the prior Lua file.
Each complete set has its own pin. This applies only to local builds
with the interpreter requested. The root CMakeLists.txt now diagnoses
a request that would otherwise choose the native fallback.

tests/tools/fledge_income_interpreter_auto.py passed with the pinned
compiler for fixed and float selection. It exercised the three and
four file cases, disabled interpreter, symlink, changed entry, ID,
old twin, and changes with timestamps preserved to both C++ and Fledge.
A desktop configure with NEMI_FLEDGE_HEADLESS=OFF and
NEMI_FLEDGE_INTERPRETER=ON failed with the expected diagnostic.
The separate CTest added in daf8be17d1 passed both Income and Pulse
and the context-local C++ probe on the deterministic Pulse build.
This changes configuration only. Runtime timings are in the interpreted
twins handoff. Next provide the pinned interpreter in source kits after
checking the distributable library. Progress 31.4% moved, 59.9% written.
