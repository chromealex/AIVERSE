# Studio preview sessions accept the game's model roots (2026-12-05)

Branch: `fix/preview-models-path-dec05`. Code commit: `c2c7a30bd57078b3e2fe871a9f2cd65f5f3282c8`.

## Problem
Mac capture job 40: independent preview sessions (`studio_preview_session`) failed every frame with
`models/sculpt.glb: Model path is outside supported project content`. `StudioScene::syncDocumentModels`
accepted only `content/` model paths, while the game reads authored model paths relative to the project
root (`platform::readContentFile`). Strict preview sessions turn the rejection into a failed frame; the main
Scene silently showed a proxy for the same entity.

## Change
- New `apps/studio-native/StudioProjectAssetPath.h`: `studioProjectAssetNameOk` / `studioProjectAssetPath`,
  the single project-relative resolver. Accepts any project folder (`models/`, `content/`, ...). Rejects
  absolute paths, root or drive names, empty/`.`/`..` segments, backslashes, colons, NUL, names over 512
  bytes and any symlinked segment; only an existing regular file resolves.
- `StudioScene.cpp`: the existing `previewAssetPath` now delegates to it; the document model streamer
  resolves both the model path and every loader dependency (`.bin`, textures, `.wind.json`) through it.
  Same code serves the main Scene and preview sessions. The material-library texture override path and
  asset-browser model thumbnails (`loadContentModel`) still require `content/` (unchanged scope).

## Tests (real Mac evidence, job 81, Metal, Release, SHA c2c7a30bd)
- `studio_preview_asset_versions` PASS: resolver accepts `models/unit.glb` and `content/model2.glb`, rejects
  missing files, directories, `../`, absolute, `./`, `C:/`, backslash, empty and a symlinked root.
- `studio_preview_gpu` PASS (9.26 s): new section renders `models/box.obj` (StaticModel, unlit red) in an
  independent preview session with red-dominant pixels; `../box.obj` and a symlinked `linked/` root return an
  error and no pixels. Capture `preview-models-root.png` written by the test.
- Not run: the full Studio app capture driver (job 46) with a `models/` project; Vulkan/Linux.

## Next
MAIN: squash into main. Optional: rerun the job-46 driver without moving the model into `content/`.
