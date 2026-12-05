# Full-resolution effect sheets: moved to a catalog package (decision on question 1)

Pull request #315, branch `fix/pr315-dec05` (from the PR head, `main` merged; the author's commits are kept).

## Decision

The owner delegated the author's question 1 ("keep the project scan, or move the three sheets out of
`engine/assets`?"). Answer: **move them to the package catalog**; the scan is reverted.

Why:
- `docs/packages.md` and the `aiverse-packages` skill: heavy optional content lives in AIVERSE-PACKAGES,
  "a project downloads only what it uses", and `aiversebuild` "packs only what the project holds". The
  three sheets (5.2 MB) are optional: no engine code names them. They came in on 2026-11-24, after the PBR
  libraries left the engine for the same reason (2026-11-22).
- Simplest engine: no second project scan, no list of file names inside the build tool, and no blind spot
  for paths built at run time (Lua concatenation, native modules), which the scan could not see.
- It also shrinks the Studio download: `tools/release/package_engine.py` ships `engine/fx/physis` whole.
- `engine/materials` keeps its scan: its only file is the checkerboard the editor's empty project copies,
  which is a different case (an engine default, not optional content).
- Not "next to `examples/spectrafx`": `examples/` is 5.1 MB of sources and data; 5.2 MB of PNG does not
  belong there either.

## Change

- `engine/assets/fx/physis/{fireball_full_8x8,flame_tall_full_16x4,smoke_full_8x8}.png` removed;
  `LICENSE-fx.txt` points to the package.
- `tools/aiversebuild/main.cpp` back to `main` (the PR's scan is reverted; its commits stay in the branch).
- `examples/spectrafx/fire_smoke_v2.vfx.json`: `smoke_8x8.png` and `flame_tall_16x4.png` from the engine
  (same 8x8 and 16x4 frame grids, half resolution). The example needs no package.
- `docs/packages.md` (+ru): the package in "Packages that left the engine repository";
  `docs/spectrafx.md` (+ru): how to get the full-resolution sheets.
- Feature manifest and roadmap entry updated.

## Migration

A project that names `engine/fx/physis/*_full_*` (the sheets shipped in 3.1.0 and 3.2.0): either switch to
the reduced sheet of the same name without `_full`, or `aiverse_pkg.py add fire-smoke-flipbooks` and name
`fx/flipbooks/<file>`. Only the example did so in this repository; templates in the catalog were not searched.

## Catalog package

`vfx/fire-smoke-flipbooks` 1.0.0 in AIVERSE-PACKAGES: branch `add-fire-smoke-flipbooks`, commit `fb6daef`,
pull request chromealex/AIVERSE-PACKAGES#6 (open; the direct push to its `main` was not allowed from this
session). Kind `content`, CC0-1.0, mount `fx/flipbooks`, `official`, `minEngine` 3.1.0, one preview made from
the sheets.

Payload: `"source"` = this repository at commit `a070a063742cf1b4f426e6e8efa381f80b9a6855`, folder
`catalog-payload/fire-smoke-flipbooks` (the three PNGs, byte-identical to `engine/assets/fx/physis` before the
removal, and their `LICENSE-fx.txt`). The next commit (`4db548cce`) removes that folder, so the squash into
`main` does not carry it; keep the branch `fix/pr315-dec05` until the catalog has released the package (its
`publish` workflow fetches that commit once and turns it into the release `fire-smoke-flipbooks@1.0.0`).

The engine pins nothing: a project pins the version and archive hash in its own `aiverse.lock` on `add`.

Catalog checks (run): `tools/catalog.py check` 43 packages, 0 errors; `tools/test_catalog.py` ok;
`tools/catalog.py publish --dry-run` builds it from the source commit, 5074 KB, sha256 `bcc70aca86d7…`;
the built zip holds the manifest, README, `LICENSE-fx.txt` and the three PNGs, whose sha256 equal the
engine files (`ce5825cf…`, `3b88b1e1…`, `851036e3…`).

Order: merge AIVERSE-PACKAGES#6 before (or with) the squash of #315.

## Verification

- Container (python only): `tools/agents/check_feature.py`, `tools/layers/check_layers.py`,
  `tools/genre/check_registry.py`, `tools/skills/catalog.py check`, JSON parse of the changed files;
  `git grep` finds no remaining `_full_` sheet name outside history/evidence files. Results: PR comment.
- Mac job `studio_spectrafx_fire_smoke` (the example with the reduced sheets) and a `aiversebuild` build:
  result in the PR comment.
- Pack size: the removed files are exactly the ones the author's measured "after" left out, so an empty
  project's web pack should be the measured 2 338 230 bytes; not re-measured here.
- Not run: a packaged game, a visual comparison of the example at half-resolution flipbooks.
