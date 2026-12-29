# Models of trees and their cards in Fledge

- New in `engine/fledge`: `whole_trees.fdg` (`TreeModel.cpp`: all six kinds of models, ages), `whole_tree_cards.fdg` (tree part of `ModelCards.cpp`), on
  `whole_model.fdg`. `ModelCards.cpp` is now written completely. The C++ stays until its callers move.
- Compared with the C++ of 71045111d8 by a program outside the tree on about 6000 random trees: 230 million numbers, pixels, names and errors, all the same. Module
  tests pass.
- Not written yet: `ArborLifeResident` of `TerraWeaveArborLifeModel.h`, which sends a growing tree to the card; it comes with the upload of `Model.cpp`.
- Not measured: speed; shoots are painted without threads. Not built: the whole engine after this stage.
- Next: `WindRig.cpp` with `TerraWeaveArborWind.h`, then loading with pictures (`ModelFiles.cpp`) and the upload in `Model.cpp`.
