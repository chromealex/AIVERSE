# Parallel branches no longer conflict in site.json because of the roadmap

Branch `fix/site-feed-row-lines`, base `main` at 25a0faacfc. Code commit bd393a5349.

## Problem

`docs/devlog/live/site.json` holds one line per entry, but the version data and all systems with their roadmaps were one
line of about 490 KB. Every PR adds a roadmap row and the `Site` check requires a fresh feed, so after each squash into
main all other open PRs conflict in this file, also when the rows belong to different systems.

## Change

`live_feed` writes every system and every roadmap row on its own line. The JSON data is the same; only line breaks and
the key order differ. `site/live.js` parses the file as JSON and is not changed.

## Evidence

Two branches that add a row to two different systems: `git merge-file` conflicts with the old layout and merges cleanly
with the new one, and the result is valid JSON with both rows. Parsed old and new feeds are equal. `tests/site_web_demos.py`
(11 tests, one new), `build.py check` and `tests/site_live_parity.mjs` in Chromium (42 checks) pass on Windows.

## Limits

Two rows added at the same place of the same system still conflict, as they do in `systems.json`. Branches made before
this change conflict once more: regenerate with `build.py feed`.

## Not run

Engine builds and the Mac quick gate: no engine code changed.

## Next step

Review; squash into main.
