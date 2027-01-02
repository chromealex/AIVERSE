# Headless selection from the pinned release compiler

Implementation 75256aec58.

Follow the compiler setup in fledge-port-for-codex-2026-12-29. With no
explicit NEMI_FLEDGE_SOURCE, an absolute FLEDGE pointing to the release
binary identifies its checkout. Keep the existing compiler version,
runtime file, content and platform checks. Ignore relative commands.
The implicit checkout is not cached. Keep FLEDGE exported on subsequent
configuration or set NEMI_FLEDGE_SOURCE explicitly.

The lightweight AUTO fixture passed 38 configurations, including source
precedence, changing the environment, and deliberate native selection.
The first root configuration exposed a conflict between the four-argument
standalone builder and the two-argument tool builder in platform/cmake.
Renamed the standalone builder and added a regression call in both
CMake fixtures. Server-only, combined and headless configurations passed.

Reconfigured the root deterministic Skirmish build on macOS x86_64 with
both cache overrides unset and no NEMI_FLEDGE_SOURCE environment variable.
Confirmed AUTO, an empty checkout cache, program.c.o and no main.cpp or
nemi_game on the headless link line. The three affected tools once again
link nemi_tools_fledge in the generated build rules. Only the headless
target was built here. All 12 fledge_headless tests passed in this root
build. The separate arm64 Skirmish fixture passed all 13 tests including
the community host. The first run of the arm64 test set used the old twin
lookup and caught the duplicate-source mismatch fixed by 5656080ef8.

Progress 31.3% switched and 57.5% written. Projects requiring unported
custom sources and protected assets still need a native build.
