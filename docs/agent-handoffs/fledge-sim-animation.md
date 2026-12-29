# Fledge port, area sim: director, changes of poses, figures

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-capture.md.

## Done

- `motion_path.fdg`, `motion_director.fdg`: ways, moments and motions of `engine/animation/director/`.
- `pose_change.fdg` (recovery after a cut, physical blend), `pose_other.fdg` (poses for another skeleton), `root_motion.fdg` (motion of the
  root, marks), `work_shares.fdg` (budget of animation).
- `figure_map.fdg` (humanoid and generic retargeting), `traversal.fdg` (feet on the ground, walls and ropes).
- `lipsync.fdg` is the package of `libraries/fledge`, moved into the engine. It replaces `nemilib/animation/LipSync.h`.
- `clipinfo` builds again: the names of the layers of an animation controller were lost in the port of the controllers.

## Checked

- Old and new code with the same random data, 600 runs (figures 40): recovery, marks, shares, generic and humanoid retargeting, ground and
  walls have the same bits. Physical blend differs by at most 1.2e-7, roots by 1.2e-6. Keys of the lips differ by at most 1.8e-5, in 1 run
  of 40 their count differs by one. Motions of the director:
  95 % of 616 thousand numbers have the same bits, 19 differ by more than 1e-4 (at most 2.4e-4), in turns of limbs that reach for a target. Digests of the old code are in `tests/fledge/motion.cpp`.

Microseconds before and now: recovery 28.8 and 15.3, physical blend 7.7 and 7.6, retarget per draw 2.41 and 1.57, roots 21.0 and 11.9,
shares 0.89 and 0.72, humanoid 6.3 and 4.9, ground 1.31 and 1.12, lips 114 and 45, motions of the director 389 and 311.
Still slower: marks 0.82 and 0.89, generic 6.9 and 7.1, walls 2.0 and 2.6. Two parts of the director that only the editor calls one
by one: ways 6.6 and 7.8 for 280 calls, moments 2.8 and 5.6 for about 100 calls; most of it is the way into Fledge.

CTest for animation, motion, capture and retargeting: 67 of 70 pass, 2 for Vulkan are left out by CTest for want of a driver in its
environment. Run by hand with lavapipe both of these pass (the twins of the director and of the capture). 1 program was not built:
`nemi_vivid_motionweave_tests`.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

The slower parts above. Then the rules of games in `libraries/include/nemilib` on the packages of `libraries/fledge`.
