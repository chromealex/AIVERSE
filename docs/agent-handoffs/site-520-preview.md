# Site: the 5.2.0 work shown before it lands in main (2026-12-24)

- Main carries only site data here: eleven devlog entries, their frames, roadmap rows and the pins of nine demo pages. The code is in
  branch `5.2.0`, so entries and rows say `in-progress` with target 5.2.0 and link to files in that branch.
- Demo pages are the verified builds of `5.2.0` (b80c397d6, and fdbad3306 for `artifact-player`); the first publication needs `--demo-root`.
- Conflicts when `5.2.0` lands in main: take the side of `5.2.0` for entries and `systems.json`, then run `feed`.
- The published `artifact-player` page links to files in branch `5.2.0` (they are not in main yet), so its pin of `index.html` differs from
  the archive. Keep this pin; gh-pages holds the page.
- Checked: `build.py check` 0 errors, `site_live_parity.mjs` passed, all nine pages opened in Chromium with WebGL 2 without errors.
- `tests/site_web_demos.py`: one failure that main already had, roadmap row `accept-engine-release-510` names a missing parent.
- Not done: no entry for the NEREID run-up, no ready frames of it.
