# fledge-media — drawn water

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Water and caves came to this thread on 2026-12-29.

- `water_budget.fdg`, `ripple_plan.fdg`, `water_looks.fdg`, `water_scene.fdg`; exports in a file of their own, `exports/water.fdg`.
- `engine/render/fledge/WaterRules.cpp`, `engine/world/fledge/WaterScene.cpp`. The headers keep types and declarations.
- `nereidPackActiveRipples` and `selectRippleAtlasSlot` take spans. `nereidLinkedRiverHalfWidth` is inside of the Fledge code now.
- Five tests of `tests/render/nereid_*` link `nemi_engine`, because the headers have no code any more.

Checks and times: docs/fledge/water.md. Digests of the old code: tests/fledge/water_rules.cpp, water_scene.cpp (GCC 13 and Clang 18).
Files that use the changed headers passed a syntax check.

NOT RUN: a build of the whole engine, the five tests above in their new form, frames of a scene with water, `FloatReal`, MSVC, macOS, phones.

Next: caves (`engine/world/TerraWeaveCaverns*`, `engine/render/TerraWeaveCaverns*`), calculations first.
