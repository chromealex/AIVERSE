# fledge-world — stage 6: sight, streets, cells of maps, bodies, hair and looks of people

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: what units see on flat and round maps (`fog_sight.fdg`, `planet_sight.fdg`), streets for traffic (`traffic_net.fdg`), cells of a map
  (`map_cells.fdg`); for people the shapes of faces (`face_shapes.fdg`, `near_surface.fdg`), picking (`skin_pick.fdg`), weights of skin
  (`skin_weights.fdg`), hair (`hair.fdg`, `hair_contacts.fdg`), looks and surfaces (`look_*.fdg`, `people_*.fdg`) and the shape of the body
  (`body_shape.fdg`). The C++ of these is deleted; headers keep the types and `.cpp` files next to them check the settings and call Fledge.
- `HumanGroomRuntime` keeps all strands in flat lists; `guides()` gives views into them. The two workspaces of contacts are one, `GroomPoints`.
- `appearanceFields()` is a function now: the table of controls is in `look_fields.fdg`.
- `tools/layers/check_layers.py`: the core of VIVID may include `engine/fledge/Call.h`, because its arithmetic is Fledge. The checker also reports 70
  inversions of tiers for wrappers in `engine/fledge` of all areas; they were there before this stage and are not a part of it.

Results in a Linux container (GCC 13, `-O3`), on the tree merged with the shared branch:

- 35 of 35 test programs passed: those of this area in `tests/fledge` and those of `tests/vivid` that need no graphics card.
- `nemi_tests`: vision_ 30 checks, traffic 31774, road 201, grid_fields 28, gen_ 388, city_ 231493, kits 16; none failed.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a graphics card, the float mode of the new parts, `check_feature.py`.

Next: the rest of `engine/character/vivid` (faces, import, MetaHuman adapter, wardrobe, preview), buildings, the logic of games.
