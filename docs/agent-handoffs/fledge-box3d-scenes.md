# Box3D in Fledge, stage 2: whole scenes give the same bits

Package `packages/box3d` of the Fledge repository, branch `claude/box3d-package`, commit `0bcec7f1`. No pull request yet, nothing in the engine calls it,
`third_party/box3d` is untouched. Branch here: `claude/project-thread-qehr4v`, lands in `claude/project-thread-85kgdi`.

Checked against the C library without FMA (`-ffp-contract=off`, `NDEBUG`), one thread, all numbers bit by bit:

- 24 kinds of single functions, 2000 random cases of each: all equal (kinds 0 to 17 also with 30 000 cases, before the last mends).
- 29 scenes: every shape, piles, a pyramid, grid, wave and torus meshes, a height field, bullets, 11 kinds of joints, a compound, moving meshes, 120 bodies on
  one plate, a moving plate. The state of every body after each step is equal: scenes 0 to 24 with 9 seeds and 600 steps, the last four with one seed and 300 steps.
- The same scenes with random calls before each step (bodies, shapes and joints made and destroyed, types, forces, limits, filters, explosions, 110 setters),
  own filter and pre-solve functions, and after each step all events, 169 getters, contact data, rays, casts, overlaps and the mover:
  28 scenes with 20 seeds and 300 steps, the scene of wheels with 11 seeds and 200 steps. All equal, 571 runs.
- The SSE build of the C library gives the same bits too: 29 scenes, 3 seeds, 200 steps with random calls.

Where the package is not like the original on purpose:

- An explosion passes over meshes, height fields and compounds that belong to a dynamic body. The original reads a null pointer there.
- Positions that are not numbers do not stop the program: the first edge is taken, or no contact is made. In the scene of wheels random calls make the original
  itself blow up (it says "unstable"); from that step on nothing is compared, and the original sometimes never comes back.
- The function that filters pairs and the one asked before a contact are never missing; the default ones say yes. With the flag for pre-solve events set and no
  function given, a bullet makes the original jump to a null pointer.

Speed, one run each of 600 steps, seconds, C scalar / C with SSE / Fledge: grid mesh 0.027 / 0.013 / 0.069, wave mesh 0.037 / 0.019 / 0.104, 120 bodies on a plate
0.304 / 0.176 / 0.417. So 1.4 to 2.8 times slower than scalar C and 2.4 to 5.5 times slower than SSE. Tuning comes last.

Not done: recordings, their player, snapshots, the hash of a world; tests inside the package; more than one thread; memory was not measured; macOS and
Windows were not run. Fledge's own test run was not started for the package.

Next: recordings.
