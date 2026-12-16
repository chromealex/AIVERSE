# The release_tools test passes when the temporary folder is inside the home folder (Windows)

Branch `fix/release-tools-test-home-temp`, base `main` at affc2c4b13. Code commit 5dcb37f7e2.

## Problem

CTest `release_tools` fails on Windows with the default `TEMP`, which is inside the user profile. The test writes a
build path into a fake binary. That path also starts with the home path, so `release_assets.scan` reports
`Game.app/Game: build, home path`, while the test expects `Game.app/Game: build path`. Windows CI passes.

## Change

The assert looks for `Game.app/Game: build`. The scan is unchanged.

## Evidence

`tools/release/test_release.py` on Windows: fails before the change with the default temporary folder; after it passes
with the temporary folder inside and outside the home folder.

## Not run

Linux, macOS, the Mac quick gate.

## Next step

Review; squash into main.
