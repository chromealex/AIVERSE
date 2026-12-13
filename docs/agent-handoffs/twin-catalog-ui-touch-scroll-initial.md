# Compute twin catalog: list ui.touch_scroll

Base: main at 6f519a770c. Branch `fix/twin-catalog-ui-touch-scroll`, code commit cb67343515.

## Problem

Commit 6f519a770c (touch scrolling with inertia) added `// GPU-TWIN: exempt` to `engine/ui/UiTouchScroll.h` but no row in `engine/compute/ComputeTwinCatalog.h`. The ctest `compute_twin_catalog` (`tools/compute/check_twin_catalog.py`) fails on main, so every PR fails it:

`compute_twin_catalog: engine/ui/UiTouchScroll.h: has a `GPU-TWIN: exempt` marker but engine/compute/ComputeTwinCatalog.h does not name this file`

Seen in https://github.com/chromealex/AIVERSE/actions/runs/49143949930, job "Linux arm64 gcc".

## Change

One row in `engine/compute/ComputeTwinCatalog.h`: `X("ui.touch_scroll", "ui", "engine/ui/UiTouchScroll.h", "", Exempt)`. The logic is per-gesture UI control code, so it stays exempt from a GPU twin. No behaviour change.

## Verification

- `python tools/compute/check_twin_catalog.py .` prints `compute_twin_catalog: OK, 177 algorithms (55 bit-exact, 55 tolerance/conservative, 67 exempt), 39 support headers`.
- `tests/compute/compute_profile_test.cpp` built with MSVC (`cl /std:c++20`) and run prints `compute_profile: OK (177 catalogued algorithms)`.
- No new test: the catalog check and the profile test are the tests.

## Not run

- Linux and macOS builds, the full test suite. Fork CI is the gate.

## Next step

Open the PR; confirm `compute_twin_catalog` passes in CI.
