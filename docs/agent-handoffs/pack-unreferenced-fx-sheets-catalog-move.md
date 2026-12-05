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

## Catalog package (to publish; this session has no write access to AIVERSE-PACKAGES)

Folder `vfx/fire-smoke-flipbooks/` of AIVERSE-PACKAGES; `files/` = the three PNGs from
`engine/assets/fx/physis` at the parent of this branch's removal commit, plus `LICENSE-fx.txt` of that
commit. Publish it before or with the squash of this PR, so projects have the migration path.

```json
{
  "schema": 2,
  "id": "fire-smoke-flipbooks",
  "version": "1.0.0",
  "kind": "content",
  "category": "vfx",
  "title": "Fire and smoke flipbooks (full resolution)",
  "title-ru": "Атласы огня и дыма (полное разрешение)",
  "summary": "Three CC0 flipbooks at full source resolution: fireball 8x8, wispy smoke 8x8, tall flame 16x4.",
  "summary-ru": "Три CC0-атласа в полном исходном разрешении: огненный шар 8x8, дым 8x8, высокое пламя 16x4.",
  "description": "Full-resolution versions of the engine's PHYSIS sheets (Unity free VFX flipbooks, CC0), with per-frame edge fade. Installs into fx/flipbooks; name a sheet as fx/flipbooks/<file> in a SpectraFX SpriteOutput.",
  "description-ru": "Версии листов PHYSIS из движка в полном разрешении (бесплатные VFX-атласы Unity, CC0), с затуханием краёв кадра. Ставятся в fx/flipbooks; в SpriteOutput SpectraFX лист называется fx/flipbooks/<файл>.",
  "license": "CC0-1.0",
  "minEngine": "3.1.0",
  "official": true,
  "authors": ["AIVERSE"],
  "homepage": "https://github.com/chromealex/AIVERSE",
  "tags": ["vfx", "flipbook", "fire", "smoke", "spectrafx"],
  "provides": {"textures": ["fireball_full_8x8.png", "flame_tall_full_16x4.png", "smoke_full_8x8.png"]},
  "install": {"mount": "fx/flipbooks"}
}
```

README: what the sheets are (source, licence and processing from `LICENSE-fx.txt`), the install command,
the path to name, and one preview (a frame strip of each sheet).

## Verification

- Container (python only): `tools/agents/check_feature.py`, `tools/layers/check_layers.py`,
  `tools/genre/check_registry.py`, `tools/skills/catalog.py check`, JSON parse of the changed files;
  `git grep` finds no remaining `_full_` sheet name outside history/evidence files. Results: PR comment.
- Mac job `studio_spectrafx_fire_smoke` (the example with the reduced sheets) and a `aiversebuild` build:
  result in the PR comment.
- Pack size: the removed files are exactly the ones the author's measured "after" left out, so an empty
  project's web pack should be the measured 2 338 230 bytes; not re-measured here.
- Not run: a packaged game, a visual comparison of the example at half-resolution flipbooks.
