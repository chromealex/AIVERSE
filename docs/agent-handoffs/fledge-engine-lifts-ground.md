# Fledge port: lifts and the ground of buildings

Branch `claude/project-thread-85kgdi`, target `6.0.0`. Follows `fledge-engine-units-frames.md`.

- `engine/fledge/building_ground.fdg`, `lift_frames.fdg`, `lift_layout.fdg`, `lift_model.fdg`; C++ sides in `engine/buildings/fledge/`.
- `BuildingNavSource` finds the steps between neighbouring columns once and keeps them; `link` is a look into a table.
- `BuildingLiftSnapshot` has its fields in the order of Fledge's `LiftNow` (largest first), so lists cross as they lie. Name the fields when you
  write a struct that crosses: its order in C is not the order in the Fledge file.
- Checked: 20000 packets, a true and 1500 damaged layouts, 1500 damaged models, 60 buildings, old C++ against new, fixed and float mode, gcc.
  Digests: `tests/fledge/building_ways.cpp`.

NOT RUN when written: the building tests of CMake on the merged state, clang, MSVC, WebAssembly, macOS, iOS, Android, whole `nemi_tests`.

Next: `BuildingNavMeshBridge.h`, `BuildingGraphOwnerAdapters.h`, `BuildingGlbWriter.h`, then the manifests of water and the land that is drawn by tiles.
