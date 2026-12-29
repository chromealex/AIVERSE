# Buildings of Studio in Fledge: the report, the kept recipe, stale materials

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/house_report.fdg` (call in `exports/live.fdg`, C++ `functionalBuildingReport` in `engine/toolkit/fledge/Houses.cpp`): what the
  form of Studio shows about a building (rooms, sockets, roof, furniture, lights, damage) and the recipe that lies beside its model. The
  structure is worked out once in Fledge; about 270 lines of C++ in `StudioBuildingGeneration.h` are gone.
- `apps/editor/fledge/building_upkeep.fdg` (calls of `building_step`): which materials are watched, what made the building, where its recipe is,
  whether it is stale. Reading files and SHA-256 stay with Studio.
- Checked, old code beside new in one program. Reports and recipes of 12,900 buildings that can be built and 47,100 that cannot, plus 5,000
  with courtyards: 0 differ. Upkeep: 18,000 comparisons, 0 differ.
- On purpose: a recipe path with `\` or `:` is refused as outside of the project.
