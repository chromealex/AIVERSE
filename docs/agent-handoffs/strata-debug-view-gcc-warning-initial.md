# The strata_debug_view test builds with gcc and -Werror again

PR pending.

## Problem

Since 60da8ed2f the CI jobs Linux x64 gcc, Linux arm64 gcc and Windows MinGW stop at `tests/render/strata_debug_view.cpp:314`: `a={};` on a `FrameStats`. gcc reports the empty `std::optional` of the temporary as `-Wmaybe-uninitialized`, and `-Werror` makes it an error. The other targets of those jobs are not built, so no test runs there.

## Change

`tests/render/strata_debug_view.cpp`, `testFrameWindows`: the reset assigns from a named default `FrameStats` instead of `{}`. The assertions do not change.

## Verification

- Fork CI run 47344762149: target `aiverse_strata_debug_view_tests` built with `-Werror` and the test `strata_debug_view` passed on Linux x64 gcc, Linux arm64 gcc and Windows MinGW (cross, Wine).
- Not run: MSVC, clang, macOS (they did not report the warning).

## Next

Nothing.
