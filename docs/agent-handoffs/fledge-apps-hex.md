# Fledge, apps: stage 57, bytes as digits

Layers of a map in its history, pictures of materials and scenes, chunks of SPECTRA checkpoints and ids of assets were each written as digits
by a loop of their own. They use `std/encoding` of Fledge now: `bytesToHex` and `hexToBytes` in `apps/editor/fledge/ResourceRepair.h`.

Compared outside of the tree with the C++ from before: 8000 random layers of the four kinds of numbers, half of them also damaged: the same
digits, values and messages. A layer of 1025 x 1025 heights: writing 8.9 ms before, 2.1 ms now, reading 21.8 and 3.9 ms.

`StudioScene.cpp`, `StudioAssetCatalog.cpp`, `MaterialOps.cpp` and `MapHistoryPersistence.cpp` pass a syntax check. Not run: the full build,
CTest, Studio, Windows, macOS.

Next: other rules of the editor and `tools`.
