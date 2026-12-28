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

What is left of these headers passes the data on. `EffectFile.cpp` takes an effect over in the binary form of the module `reflect`, so the order of
the fields there and in `fx_effect.fdg` is the same. `fx::parseEffectText` reads the text of a file at once; `parseEffect` is for a `Json` that is
there already.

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

The hash of the smoke picture in `fx_shapes.fdg` repeats the one of the package `noise/picture`. It goes away when the engine is pinned to
a Fledge that has the package.
