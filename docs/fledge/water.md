# Fledge in the engine: drawn water

Rules: [Fledge in the engine](../fledge-in-engine.md). Water of the simulation, its surface, ripples and seas: [world](world.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| What water may cost: four levels, their marks, going from one to another, fading of mirrors, how many rings are shown and how strong the last one is, watching the time of a frame | `engine/fledge/water_budget.fdg` | C++ of `engine/render/NereidWaterGovernor.h` |
| Rings of a frame: who chooses them (processor or card) and why, times seen before, the picture with all rings, which rows of it changed | `ripple_plan.fdg` | C++ of `NereidRippleScheduler.h`, `NereidRippleFeedback.h`, `NereidRippleAtlas.h` |
| Which shaders draw water: waves, optics, the picture behind it, phones; ranges of triangles in one draw, their boxes, which are seen, one plane of a mirror | `water_looks.fdg` | C++ of `NereidWaveLodPolicy.h`, `NereidMobileLite.h`, `NereidRangeBatch.h`, `NereidRangeBounds.h`, `NereidCapturePolicy.h`, `NereidWaterReflectionPolicy.h` |
| Waters of a scene: which are near, how fine they are, where the sea around the camera starts, how a waterfall goes into the water above and below it, foam there, wind, the camera under water | `water_scene.fdg` | C++ of `engine/world/NereidWaterScene.h`, `NereidCascadeScene.h`, `NereidWindField.h`, `NereidWindPresentation.h`, `NereidUnderwaterView.h`, `NereidSurfaceResident.h` |

C++ sides: `engine/render/fledge/WaterRules.cpp`, `engine/world/fledge/WaterScene.cpp`. Exports: `engine/fledge/exports/water.fdg`.

Still C++: buffers and textures of the card, the order of work in `NereidWaterScene::update` and `draw`, comparing two sources, `NereidSeaScene.h`,
`NereidFloodVisualScene.h`, `NereidConfluenceScene.h`, the bridges to effects. They hold ECS components and handles.

## Checks

The old headers and the new code gave the same bits for the same random numbers: 20,000 budgets, marks and draws, 60,000 frames of 100 governors, 100 atlases of up
to 400 packets, 200,000 waters seen by a camera, 400,000 waterfalls that meet lakes and rivers (232,754 of them joined), 200,000 places in the wind, 50,000 cameras
near a surface. `tests/fledge/water_rules.cpp` and `water_scene.cpp` keep a part of it with the digests of the old code; GCC 13 and Clang 18 agree.
Only `Fixed` numbers ran; `FloatReal` has the same functions and did not run.

`GPU-TWIN: exempt` and `SIMD: exempt`: a few numbers for each of at most 64 waters, and rows of a picture that go to the card anyway.

## Times

Linux x64, GCC, nanoseconds, new (old). The price of a call from C++ goes away with the C++ around it.

| Part | New | Old |
| --- | --- | --- |
| Picture of 256 ring packets | 69,000 to 74,000 | 153,000 to 164,000 |
| Rows of it that changed | 2,800 | 9,200 to 15,900 |
| Is a box of water seen | 96 | 102 to 125 |
| A waterfall between two waters | 880 to 1,070 | 690 to 910 |
| Wind of 16 places | 150 to 190 | 109 to 157 |
| **How fine is a river of 32 points** | 150 | 67 to 87 |
| **Is a disc near, a river of 32 points** | 39 to 69, 148 to 186 | 0.5 (the compiler took the work out of the loop) |
| **Rings for a distant tile, a step of the transition, of the governor** | 18, 22, 20 | 8, 8, 7 |
| **Shaders for a phone, 64 rings to the front** | 4, 40 to 56 | 0.5, 15 to 18 |

Bold: slower, for the work on speed before 6.0.0. A frame has at most some hundred of these calls.
