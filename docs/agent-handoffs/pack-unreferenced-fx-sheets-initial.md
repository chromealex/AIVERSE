# Full-resolution effect sheets ship only to projects that name them

PR pending.

## Problem
`aiversebuild` puts the whole of `engine/assets` into every game pack. `engine/assets/fx/physis` holds seven PNG flipbooks, 6.9 MB together. Three of them are the full-resolution versions, 5.2 MB:
- `fireball_full_8x8.png` (1.3 MB)
- `flame_tall_full_16x4.png` (2.3 MB)
- `smoke_full_8x8.png` (1.6 MB)

No built-in effect names them. The PHYSIS cues in `engine/world/PhysisNatureCues.h` and `PhysisTornadoCues.h` use the four reduced sheets beside them. In the repository only `examples/spectrafx/fire_smoke_v2.vfx.json` names two of the three; nothing names `fireball_full_8x8.png`. PNG does not compress further, so an empty project downloads 5.2 MB it never reads.

## Fix
`tools/aiversebuild/main.cpp`:
- `unusedEngineFxSheets` lists the three sheets and returns those whose path (`engine/fx/physis/<file>`) the project's own data does not name.
- `contentPack` adds them to the engine ignore rules; `placeContent` removes them from the loose content of `--no-pack`.
- `projectNames` is the project scan that `projectUsesEngineMaterials` already did, now for several paths in one pass. `projectUsesEngineMaterials` calls it and behaves as before.

A project that names a sheet in its JSON, Lua, RML, RCSS or glTF keeps that sheet. A project that cannot be scanned keeps all three. A project with `imports` in `game.json` keeps all three: imported archives are not scanned.

## Why this way
It is the rule `engine/materials` and `roads/markings.png` already follow. The four reduced sheets stay in every pack: the built-in PHYSIS effects name them in engine code, so the build tool cannot tell whether a game shows them.

## Risk
- A project that builds the path at run time (string concatenation in Lua, or a native module in `native/`, which the scan skips) loses the sheet in a packaged build. The same limit applies to `engine/materials` today.
- Only what `aiversebuild` packages changes. The files stay in `engine/assets`.

## Tests
Engine at e171e29dc, `aiversebuild --target web --estimate`, Windows. Before = `aiversebuild` built from main, after = from this branch. Size of `content.rpak` in bytes; gzip level 9, brotli quality 11.

| Project | Before | After | Change |
|---|---|---|---|
| Empty (only `game.json`), raw | 7 531 693 | 2 338 230 | -69% |
| Empty, gzip | 7 316 832 | 2 293 708 | -69% |
| Empty, brotli | 7 178 089 | 2 289 375 | -68% |

✅ `size-report.json` of the empty project: before lists all three full-resolution sheets, after lists none. `flame_16x4.png`, `flame_tall_16x4.png` and the `effects` atlas of two textures are in both.
✅ A project with one JSON file that names `engine/fx/physis/smoke_full_8x8.png`: the pack keeps that sheet and leaves out the other two (3 896 109 bytes).
✅ A project with an optional import in `game.json`: the pack keeps all three sheets (7 531 724 bytes).
✅ `aiversebuild` builds with MSVC.
⚪ No packaged game was started: the change removes files that no built-in effect names.
⚪ `--no-pack` loose content: not run.
⚪ gcc, clang, MinGW, macOS: not built.
⚪ Catalog packages other than the installed templates were not searched for the three names.

## Seen, not changed
- The empty project's pack still has `roads/markings.png` (328 kB): `projectUsesRoads` keeps everything when the project has no readable rules file.
- After this change the four reduced sheets (1.7 MB) are most of what is left of the empty project's pack.

Code commits 244762e80 and 5b0ec528f.
