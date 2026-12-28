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

Nanoseconds for a particle and a step, the best of 100 runs on a machine without other work:

| Effect, particles | Before | Now | Ratio |
| --- | --- | --- | --- |
| arcane_portal, 10163 | 41.7 | 41.7 | 1.00 |
| campfire, 1738 | 79.0 | 84.0 | 1.06 |
| fireflies, 892 | 72.9 | 69.1 | 0.95 |
| explosion_big, 630 | 12.1 | 14.1 | 1.17 |
| arcane_motes, 530 | 75.8 | 74.7 | 0.99 |
| floor_mist, 412 | 7.9 | 6.7 | 0.85 |
| fire_smoke, 276 | 13.0 | 17.3 | 1.33 |
| explosion, 204 | 12.8 | 14.0 | 1.09 |
| level_up, 141 | 11.6 | 10.9 | 0.94 |
| build_dust, 98 | 11.6 | 11.2 | 0.97 |
| death_puff, 34 | 13.3 | 16.3 | 1.23 |
| linear, 28 | 17.6 | 29.3 | 1.66 |
| display, 28 | 17.6 | 29.3 | 1.66 |
| hit_spark, 11 | 19.2 | 36.0 | 1.88 |
| arrow_hit, 9 | 18.6 | 33.2 | 1.78 |
| unit_ready, 4 | 27.4 | 61.8 | 2.26 |

Random effects with every module: 378 before, 429 now (1.14).

Large effects of the engine are as fast as before. Slower are effects of some hundred particles with many plays (fire with smoke 1.33, the big explosion 1.17)
and a world that has fewer than 30 particles in all, where a step costs about 0.3 us more. Both come from the same thing: each access to an
array reads its head and checks the bound again, for plays and emitters several times in a row. To be cured in the compiler of Fledge.

Other differences: a cube root is `pow(u, 1/3)` in 64 bits; there are at most twice as many trails as particles, and 256 more; the
generation of a play no longer reaches a wrong value when it wraps around.

The hash of the smoke picture in `fx_shapes.fdg` repeats the one of the package `noise/picture`. It goes away when the engine is pinned to
a Fledge that has the package.
