# fledge-world — stage 7: faces, MetaHuman, previews and mouths of people

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: moods, talk and idle life of faces (`face_mix.fdg`, `face_idle.fdg`), modelling of faces (`face_form.fdg`), the MetaHuman adapter
  (`metahuman.fdg`, `dressed_body.fdg`, `skin_repair.fdg`, `card_ways.fdg`), previews of motion and following joints (`people_motion.fdg`),
  scalps and the light in mouths (`mouth_shade.fdg`). The C++ of these is deleted; headers keep the types.
- `ActorMouth.cpp` is a file of its own: it belongs to the runtime layer, `HumanMouth.cpp` to the core.
- Digests of old and new are equal on random input: `tests/fledge/people_{faces,metahuman,motion}.cpp`.

Slower than before: only calls of a few dozen nanoseconds (one mood, one mouth shape, lips, teeth), which cost 20 to 60 ns more because of the
entry of an exported call. They wait for the next version of the compiler.

Merged build on Linux: 38 of 38 programs of the area passed. One of them, `nemi_vivid_human_appearance_tests`, first failed because the preview
refused a model put together by hand without the places of its joints; the old code took it, now the new one does too. `nemi_tests`: 280963
checks, 0 failed. `nemi_vivid_creator` compiles and links after its call of `ScalpSkinning::evaluate` lost the scratch list.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a graphics card, the float mode of the new parts, `renderbench`, the anatomy
demo, the Studio tests of faces, `check_feature.py`.

Next: the rest of `engine/character/vivid` (import, DNA, wardrobe, LOD, walk preview), buildings, the logic of games.
