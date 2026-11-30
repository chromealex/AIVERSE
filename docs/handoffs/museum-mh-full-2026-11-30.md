# Handoff: museum MetaHumans through Studio's package step (branch `museum/mh-full`)

Feature manifest: `docs/features/museum-mh-full.json`. Area rules: `docs/agents/motionweave.md` (VIVID),
canonical contract `docs/vivid.md`. Never merge into `main` from this branch; MAIN integrator squashes.

## State inherited (commits up to `a4c137d30`, previous agent)

- Card textures with alpha=255 (rectangles): the package step bakes the companion coverage atlases
  (metahuman-to-glb, pinned SHA in `tools/renderbench/museum_metahuman_maps.json`) into alpha; Bo/Bruce too.
- White mouth: `bake_materials.cjs` attaches T_Teeth_BaseColor/Normal/mouthOcc (teeth colour forced opaque).
- Mac queue jobs `vivid-1` (build + package + close-ups) and `vivid-2` (ctests) were queued; results are in
  `/Volumes/KINGSTON/aiverse-buildq/done/` once the Mac is reachable. **Not read by this session.**

## Stage A — 2026-11-30 (Windows PC session): UE read-only export, Bruce jacket fix

Code commit: `110c6deba22456922bfebeb724a8855d32ad7600` (on top of `a4c137d30`; `origin/museum/windows-main`
had nothing new at `5b3e9396b`).

### UE export (project `D:/Projects/editor-game/Project/EditorGame.uproject`, UE 5.7.4, strictly read-only)

Nothing was saved, created, moved or deleted in the project; only assets were loaded and textures exported
with `AssetExportTask` + `TextureExporterPNG` to `D:/AIVERSE-exports`. The editor had pre-existing dirty
packages that are NOT ours (`/Game/SM_MERGED_StaticMeshActor_52`, maps `ResidentialHouses`,
`Swimming_Pool`); they were left untouched and unsaved.

- **Bruce's outfit found.** The companion `bruce.glb` materials `MID_M_techwear_bodyShapeG_MH_Jacket_66`,
  `MID_M_Tecwear_MH_Pants_67`, `MID_M_Tecwear_MH_Shoes_68` come from the Fab outfit
  `/Game/Fab/MetaHuman_Techwear_Outfit` (MICs `M_techwear_bodyShapeG_MH_Jacket`, `M_Tecwear_MH_Pants`,
  `M_Tecwear_MH_Shoes`, master `.../Common/Materials/M_fabric_simpler`). The outfit has **no base-colour
  texture**: colour is procedural (layer colours × masks), so the companion baked a 1024² BaseColor whose
  island padding is smeared — the "spikes".
- Exported to `D:/AIVERSE-exports/bruce-techwear/`: `textures/` (4096² `techwear_bodyShapeG_Jacket_Mask_Map`,
  `..._Jacket_AO_Map`, `techwear_bodyShapeG_Normal`, `techwear_Pants_Mask_Map/Normal`, `techwear_AO_Map`,
  `techwear_Shoes_Mask_Map/AO_Map/Normal`, plus the tiling micro/macro maps), `techwear_materials_ue.json`
  and `M_*_ue.json` (all scalar/vector/texture/static-switch parameters), `mh_materials_outfit.json` (the
  overlay). Reproducible with `tools/renderbench/ue_export_outfit.py` (config `D:/AIVERSE-exports/tools/bruce_outfit.json`).
- Master graph read through `MaterialEditingLibrary` (inputs + output pin names): A =
  lerp(diffuse_color_1, diffuse_color_2, **Masks.G**); B = B_diffuse_color_1 by **Masks.B** (switch
  "MaterialB option"); C = C_color by **AO.A** (switch "DoMaterialC"); AO = AO.R; Masks.R = wear/variation.
- **Strand grooms: NOT exported — blocked.** 177 GroomAssets exist (Ada/Bruce/Taro use plugin wardrobe
  grooms, e.g. `/MetaHumanCharacter/Optional/Grooms/Bindings/Hair/WI_Hair_S_Casual`), but UE 5.7.4 has no
  GroomAsset exporter (exporter list checked: no Alembic/USD groom exporter), Python exposes no strand
  data, the grooms carry no source `.abc` (only `Hair_HA556` names `C:/Users/xuchenke/...HA556.abc`,
  absent), and the MetaHuman Character pipelines present (Default/Legacy/UEFN) assemble INTO the project
  (forbidden) — there is no DCC export pipeline here. Our engine also has no strand import path
  (`HumanGroom` is cards + procedural guides). Options for later: a read-only C++ commandlet reading
  `FHairDescription` (needs a plugin build — touches the project), or Epic's DCC export on a scratch copy of
  the project.

### Code (shared tools, no museum-only hack)

- `tools/vivid-dna-import/bake_materials.cjs` cloth path: optional `params.layers`
  (`[{texture, channel, color}]`, composited over the A blend), `ao_channel`, and
  `calibrate_colors_from_gltf` (each colour = median of the exported glTF colour map over texels the source
  masks give to that colour alone, AO divided out; < max(8, texels/4096) samples keeps the authored colour).
  Existing specs are unaffected (defaults: no layers, AO channel R, no calibration).
- `tools/renderbench/museum_metahumans.py` `merge_outfit()`: `<incoming>/<name>/outfit/mh_materials_outfit.json`
  + `outfit/textures/` replace companion specs with the same `material_name`; maps merged by hard link/copy
  into `<out>/maps/<name>.merged`; a newer overlay triggers a rebake. Same hook in `museum_assets.py`.
- `tools/renderbench/ue_export_outfit.py`: editor-side read-only exporter (refuses an output inside the project).

### Tests actually run (Linux container, node 22.23.5, pinned tooling)

- `node tools/vivid-dna-import/test_bake_materials.cjs /tmp/mhtool /tmp/bt` — PASS (new case: layer stack
  G/B/AO-alpha, calibration ignores padding spikes, missing layer map rejected; old cases unchanged).
- `python3 tools/renderbench/test_museum_outfit_overlay.py` — 2 tests OK.
- End-to-end: `museum_metahumans.py /tmp/brucein /tmp/bruceout --tooling /tmp/mhtool` with the companion
  `bruce.glb` (pinned commit `5faa13fb`) + UE overlay — 11 material steps, 4 groom bindings, 42 s. Jacket
  calibration (linear): dark 0.019, yellow (0.72,0.36,0.02), B (1.0,0.66,0.05), C grey (0.55,0.52,0.51).
  Visual check of the rebuilt 4096² jacket map: island-border spikes gone (residual AO padding streaks only
  outside islands). Images kept local (third-party content), not committed.
- `ue_export_outfit.py` executed in the UE editor: 3 materials, overlay identical to the hand-checked spec.
- **NOT RUN:** the museum render with the new Bruce package (Mac unreachable), C++ build/ctests.

### To reach the museum

Copy `D:/AIVERSE-exports/bruce-techwear/{mh_materials_outfit.json,textures/}` to
`demos/museum/assets-incoming/metahumans/bruce/outfit/` on the Mac (≈ 115 MB; never commit), then
`run.command` rebakes Bruce. Licence: Fab listing "MetaHuman Techwear Outfit" (Fab Standard Licence per
Fab; verify the listing before distribution) — used only to rebuild Bruce's already-exported outfit map.
