# A model with all its parts, parts put together, cards far away, in Fledge

- New in `engine/fledge`: `whole_model.fdg` (render::Model for Fledge: what is drawn plus what loading and authors need), `whole_merge.fdg` (`ModelMerge.h`),
  `whole_cards.fdg` (`StaticImpostorLod.h`). The C++ stays until its callers move: `Model.cpp`, the passes, the editor.
- Compared with the C++ of 71045111d8 by a program outside the tree on 32600 random models: 46 million numbers, names and errors, all the same. What it found on the
  way: a mesh of a node that stays may also be on a node that is merged, so its parts are copied. Module tests pass: 19, 23, 23.
- One difference by intent is in "A model with all its parts" of docs/fledge/render.md.
- Not measured: speed. Not built: the whole engine after this stage.
- Next: trees (`TreeModel.cpp`, cards of trees in `ModelCards.cpp`), `WindRig.cpp`, then loading with pictures (`ModelFiles.cpp`) and the upload in `Model.cpp`.
