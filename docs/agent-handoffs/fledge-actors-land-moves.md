# fledge-actors — stage 23: shores, trees that fall, news about the land

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `shore_banks.fdg`: which corners of the ground lie at the water (TerraWeaveShorelineRaster.h).
- `fallen_tree.fdg`: the body of a tree that falls and the ground it closes (TerraWeaveFallenPhysics.h, TerraWeaveFallenNavigation.h). The settings moved
  into the new TerraWeaveFallenTree.h, which needs no physics.
- `wood_split.fdg`: splitting old cells of food in the water, the nearest wet cell to a mouth (TerraWeaveForestMicroNutrients.h, ...NereidMicroNutrients.h).
- `land_news.fdg`: whether a packet about the land can be true (TerraWeaveReplication.h).
- C++ side: engine/world/fledge/LandMoves.h and .cpp.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/land_moves.cpp` gives the digests of the C++ before in both kinds of numbers. Its
part about falling trees was compared with bodies in a physics scene, which is not in the repository's test, as not every build has the physics.
`terraweave_micro_nutrient_test`, `terraweave_stage70_sustained_test`, `terraweave_native_micro_compile_test`, `terraweave_streaming_test`,
`physis_terraweave_fall_bridge_test` and `tests/fledge/forest.cpp` pass.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: what is left in `engine/buildings`, then the systems of the land with the World of entities.
