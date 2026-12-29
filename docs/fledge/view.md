# Fledge in the engine: view

Code: `view`, `fx`, `ui`, `splash`, `spine`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Interface: stretched pictures of frames and buttons | `ui_patch.fdg` | the axes in `UiPatch.h`, `UiPatch.cpp` |
| Interface: scrolling with a finger | `ui_touch.fdg` | the rules in `UiTouchScroll.h` |
| Interface: linear colours with alpha | `ui_colour.fdg` | `UiColor.h` |
| Interface: words of the screen reader | `ui_reader.fdg` | `UiScreenReader.cpp` |
| Picture of a flat map: ground, fog, dots, marks, frame | `minimap.fdg` | the drawing in `PlanarMinimap.h` |
| Particles: descriptions of effects, reading and writing | `fx_effect.fdg`, `fx_read.fdg`, `fx_write.fdg` | the reading, checks and writing in `FxEffect.cpp` |
| Particles: built-in forms and pictures | `fx_shapes.fdg` | `FxMeshes.cpp`, the pictures in `FxNoise.h` |
| Particles: effects as rows of numbers | `fx_table.fdg` | the curves and tables that `ParticleSystem.cpp` prepared |
| Particles: births, forms, bursts, rates | `fx_spawn.fdg` | `FxEmit.cpp` |
| Particles: steps, noise, forces, collisions, triggers, trails | `fx_step.fdg`, `fx_world.fdg` | the steps in `ParticleSystem.cpp`, `FxNoise.h`, `SpectraStaticSphereCollision.h` |
| Particles: drawing (corners of pictures, trails, ribbons, meshes; order; lights) | `fx_draw.fdg` | the calculations in `FxRender.cpp` |
| 2D skeletons: reading JSON and atlases | `spine_rig.fdg` | `SpineData.cpp`, `SpineData.h` |
| 2D skeletons: pose, constraints, paths, clipping, triangles | `spine_pose.fdg` | the calculations in `SpineSkeleton.cpp` |
| 2D skeletons: animations, mixes, queues, events | `spine_play.fdg` | `AnimationState` in `SpineSkeleton.cpp` |
| Particles: programs of an effect | `particle_program.fdg` | the evaluation in `SpectraParticleProgram.h` |

What is left of these headers passes the data on. `EffectFile.cpp` takes an effect over in the binary form of the module `reflect`, so the order of
the fields there and in `fx_effect.fdg` is the same. `fx::parseEffectText` reads the text of a file at once; `parseEffect` is for a `Json` that is
there already.

`Particles.h` owns the memory of all particles, plays and trails; a call of `nemi_fdg_fx_particles` gives it to Fledge in place, without a copy.
A row is an explicit `value struct` (`Particle`, `Words`, `Play`, `PlayState`, `Emitter`), and the C++ structs of the same layout are checked
against the generated header. An effect that is defined again or dropped moves the rows behind it, so nothing keeps the place of a row.

## Measurements and differences

Linux, x64, Release, GCC. Every result is equal to that of the C++ in every bit: 100000 stretched pictures, 3000 scrolls, 3000 maps,
20000 texts, all forms and pictures of particles, all pairs of a colour byte and alpha, 5363 descriptions of effects with and without faults (fields, texts of faults and what is written).

| Work | Before | Now |
| --- | --- | --- |
| Colours of 1 M pixels | 155 ms | 16 ms |
| Picture of a map | 212 us | 141 us |
| Stretched picture | 6.6 us | 5.6 us |
| File of an effect to the effect | 75 us | 68 us |
| Effect from a `Json` that is there | 57 us | 71 us |
| Effect to `Json` | 99 us | 74 us |
| One move of a finger | 33 ns | 88 ns |
| Pictures of particles, once at start | 0.39 ms | 0.51 ms |
| Form of a particle, once at start | 0.4 to 7 us | 0.6 to 19 us |

The last three rows are slower, but each runs once for an input event or once at start. Reading from a `Json` is slower because it becomes a
text first; the game reads from files, only the editor and compiled graphs have a `Json`.

Differences in the descriptions of effects: a number with an exponent is taken (before, it threw), a limit of a million is written
`1000000` in a fault and not `1e+06`, and faults of shader graphs, particle programs and files of distances come after the others.

### Steps of particles

Random effects of two kinds, simple ones and ones with every module, ran in the old C++ and in Fledge: all numbers of all particles are equal
in every bit, with one exception, the noise. It is scaled once at the end and not at each of eight corners, which moves the last bit; against
the old C++ with this one line changed it is equal too.

Nanoseconds for a particle and a step, the best of 48 runs on a machine without other work:

| Effect, particles | Before | Now | Ratio |
| --- | --- | --- | --- |
| arcane_portal, 10163 | 51.3 | 50.9 | 0.99 |
| campfire, 1738 | 100.3 | 105.7 | 1.05 |
| fireflies, 892 | 92.0 | 73.0 | 0.79 |
| explosion_big, 630 | 12.1 | 12.1 | 1.00 |
| arcane_motes, 530 | 92.7 | 89.2 | 0.96 |
| floor_mist, 412 | 8.2 | 5.7 | 0.70 |
| fire_smoke, 276 | 12.9 | 14.5 | 1.12 |
| explosion, 204 | 12.7 | 12.3 | 0.97 |
| level_up, 141 | 11.8 | 9.4 | 0.80 |
| build_dust, 98 | 11.9 | 9.1 | 0.76 |
| death_puff, 34 | 13.3 | 14.1 | 1.06 |
| linear, 28 | 17.5 | 22.5 | 1.29 |
| display, 28 | 14.2 | 22.6 | 1.59 |
| hit_spark, 11 | 19.2 | 33.1 | 1.72 |
| arrow_hit, 9 | 18.7 | 30.1 | 1.61 |
| unit_ready, 4 | 27.3 | 53.1 | 1.95 |

Slower are random effects with every module at once (373 before, 426 now, 1.14), the fire with smoke, which has many plays with few
particles each, and a world with fewer than 30 particles in all, where a step costs
0.1 to 0.2 us more: that is the call itself.

A loop reads the head of an array once only if the array is a local and nothing in the loop calls a function of C, because that could change its
length. So `_plain` in `fx_step.fdg` is for flat worlds; a curved world asks the engine where up is and goes through `_full`.

Other differences: a cube root is `pow(u, 1/3)` in 64 bits; there are at most twice as many trails as particles, and 256 more; the
generation of a play no longer reaches a wrong value when it wraps around.

The hash of the smoke picture in `fx_shapes.fdg` repeats the one of the package `noise/picture`. It goes away when the engine is pinned to
a Fledge that has the package.

### Drawing of particles

295 random effects of the same two kinds and an effect with every way to face, sort and trail (`tests/fledge/particle_drawing.cpp`) give the
same corners, runs and statistics in every bit as the old C++ with a stable sort. The old one used `std::sort`, so particles with
equal keys had no defined order; now they keep the one in which they were born.

Nanoseconds for a particle and a picture, the best of 25 runs on a machine without other work:

| Effect, particles | Before | Now | Ratio |
| --- | --- | --- | --- |
| arcane_portal, 10163 | 89.3 | 72.1 | 0.81 |
| campfire, 1738 | 308.7 | 256.4 | 0.83 |
| fireflies, 892 | 107.8 | 73.1 | 0.68 |
| explosion_big, 630 | 123.9 | 120.8 | 0.97 |
| arcane_motes, 530 | 63.0 | 45.9 | 0.73 |
| floor_mist, 412 | 219.6 | 196.9 | 0.90 |
| fire_smoke, 276 | 121.1 | 111.9 | 0.92 |
| explosion, 204 | 109.5 | 102.3 | 0.93 |
| level_up, 141 | 78.7 | 59.7 | 0.76 |
| build_dust, 98 | 110.9 | 106.1 | 0.96 |
| death_puff, 34 | 104.0 | 108.3 | 1.04 |
| hit_spark, 11 | 95.4 | 84.2 | 0.88 |
| arrow_hit, 9 | 96.8 | 110.1 | 1.14 |
| unit_ready, 4 | 92.0 | 121.2 | 1.32 |
| all together | | | 0.82 |

Random effects take 0.71 of the time with simple emitters and 0.82 with every module. Only pictures with fewer than 10 particles are slower, by
about 0.1 us for each: the call itself.

A trail is one record that is sorted, not one for each of its pieces, and what an emitter says about looks is kept in locals until the
emitter changes: reading rows of an array for each particle costs more than the arithmetic.

### 2D skeletons

12200 random skeletons with every kind of constraint, attachment, curve and animation were read, played, mixed and drawn by the old C++ and
by Fledge: all numbers were equal in every bit. After that a curve finds its place by Newton steps, not by 20 halvings, so results of
steep curves differ a little: of 1061 random skeletons 947 stay within 0.01 of the old numbers in everything (47 of these are refused by both), the rest has very steep curves, where both
are equally far from the true value (the time is found to 0.00001). A triangle that a polygon cuts is no longer three new arrays.

`SpineSkeleton.h` keeps the names. A skeleton is one set of rows for all who show it (`SkeletonData`), a pose is another (`Skeleton`), and each call
gives both in place. Read animations and attachments through it; the lists of keys are no longer public.

Nanoseconds for one step with drawing, the best of 9 runs on a machine without other work, with the calls of
[Fledge PR 89](https://github.com/chromealex/fledge/pull/89):

| Skeleton | Before | Now | Ratio |
| --- | --- | --- | --- |
| 37 bones, a clipping polygon | 12146 | 7137 | 0.59 |
| 60 bones | 4398 | 3470 | 0.79 |
| 26 bones, all constraints | 5590 | 5691 | 1.02 |
| random, 10 bones, a path | 1098 | 1258 | 1.15 |
| `mini` of the tests, 4 bones | 640 | 749 | 1.17 |

The smallest are 0.1 to 0.2 us slower: a call hands over 26 arrays.
