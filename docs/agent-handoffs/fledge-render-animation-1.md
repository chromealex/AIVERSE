# fledge-render — stage 4: animation, first part

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-calculations-2.md.

- `engine/fledge/pose.fdg`, `pose_play.fdg`, `pose_rules.fdg`: clips, layers, motions by rule, reaching, the baked table.
  `engine/render/Animation.cpp` calls them.
- `engine/fledge/pose_search.fdg`: motion matching. `engine/render/AnimationMotion.cpp` calls it.
- `engine/render/PoseCalls.h`: what these two files share to call the library.
- `packClip()` puts a clip into one piece of memory; code that makes clips itself calls it.
- `tools/fledge/generate.py` marks functions that give back a struct as inline: vector code is 1.3 to 2 times as fast, in all areas.
- STRATA, GLB and STL are now as fast as the C++ or faster. `decimate.prepare` for STRATA is in chromealex/fledge pull request 76; pin `noise`,
  `spatial` and `decimate` to main of Fledge after it is merged.

Old against new on random models, clips, animators and settings: the same bits, 300 rounds for poses, 600 for motion matching, and other seeds. Tests:
`tests/fledge/pose.cpp`, `pose_search.cpp` with `random_model.h`. Speed: docs/fledge/render.md.

Run on Linux x86-64 with GCC: all tests of Fledge that build (`ctest -R fledge_`; `fledge_shaders_gles` needs a display and was NOT RUN), the tests of
animation, motion, retargeting, video mocap core and the ones of ECS that move characters (39 of 39 after the last change). `fledge test` and
`fledge lint` of the new files: clean.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Slower than the C++ because a call into the library costs more than the work: placing joints, reaching with one leg, the times of an animator, eight
rules. The frame of a model as a whole is faster.

Next: AnimationRig, AnimationContacts, FullBodyIK, SurfaceLocomotion, AnimationController, AnimationGraph.
