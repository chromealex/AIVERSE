# Studio Rules

## 5.1.0 sprite deformation

Implementation 051e2bad6d38708247c0bc2736edfa4777dd762a on feature/aiv510_sprite_deform.
See engine/render/SpriteDeformation.h and engine/view/game/GameSprites.cpp for mesh baking and submission.
See apps/studio-web/src/panels/SpriteDeformation.tsx, apps/editor/core/UiOps.cpp and
docs/game-format.md for authoring, native preview and the two-point example.

Mac Studio and Studio session tests built. The studio_session test and tests/editor/ui_sprites_mcp.py
passed. See docs/evidence/sprite-deformation-051e2bad6d.json. The latter covers 1,025 controls including
overlap, winding, HP, invalid data and reopening two authored points. Registry audit passed.
Studio web typecheck, bundle and 530 tests passed. Confirmed the updated bundle in the Mac app.
In an isolated WebKit panel using precomputed native grids and a fixture bridge, selected the canvas,
added a third point, used the right preset, checked the three serialized controls and deleted the third.
This exercise covers panel behavior only. Drag cancellation and rendering in a running game still need
end-to-end verification with a live host.

Next before main, capture Play with mirrored and trimmed atlas frames, check shadows, benchmark dense
scenes, verify other platforms, run the merged-tree Mac quick gate and prepare the public demo.
