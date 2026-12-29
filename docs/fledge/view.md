# Fledge in the engine: view

Code: `view`, `fx`, `ui`, `splash`, `spine`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Interface: stretched pictures of frames and buttons | `ui_patch.fdg` | the axes in `UiPatch.h`, `UiPatch.cpp` |
| Interface: scrolling with a finger | `ui_touch.fdg` | `UiTouchScroll.h` |
| Interface: events, fields, what a finger scrolls, showing the keyboard | `ui_layer.fdg` | the events in `UiLayer.cpp`, `UiKeyboard.cpp` |
| Interface: where files are looked for, texts `@key` of documents | `ui_files.fdg` | the same in `UiLayer.cpp`, `Renderer.cpp` |
| Interface: linear colours with alpha | `ui_colour.fdg` | `UiColor.h` |
| Interface: the documents of RmlUi, for all that works on them | `ui_tree.fdg`, `engine/ui/fledge/Tree.cpp` | |
| Interface: the screen reader | `ui_reader.fdg` | `UiScreenReader.cpp` |
| Interface: texts that do not fit | `ui_fit.fdg` | `UiTextFit.cpp` |
| Picture of a flat map: ground, fog, dots, marks, frame | `minimap.fdg` | the drawing in `PlanarMinimap.h` |
| Particles: descriptions of effects, reading and writing | `fx_effect.fdg`, `fx_read.fdg`, `fx_write.fdg` | the reading, checks and writing in `FxEffect.cpp` |
| Particles: files of effects with their programs, graphs of shaders and volumes of distances, how long an effect lasts | `fx_files.fdg` | `FxEffect.cpp`, `fledge/EffectFile.cpp`, see "Ready" |
| Particles: who owns the effects of a view, their names, pictures, meshes, files and what lies around | `effects.fdg` over `fx_show.fdg` | `fledge/ParticleSystem.cpp`, see "Ready" |
| Graphs of effects: values and functions | `graph_values.fdg`, `json_tree.fdg` | `SpectraValueGraph.h` |
| Graphs of effects: modules, links, programs, the way of particles | `effect_graph.fdg` | `VfxGraph.h`, `SpectraGraphV2.h`, `SpectraRuntimeCodegen.h` |
| Graphs of effects: inputs from the game and their sources | `graph_inputs.fdg` | the readers in `SpectraInstanceParameters.h`, `SpectraDataInterfaces.h` |
| Graphs of effects: nodes and steps of the editor | `graph_nodes.fdg`, `graph_edit.fdg`, `graph_volume.fdg` | `SpectraAuthoring.h`, `SpectraModuleSchema.h`, the presets in `SpectraVolumeGraph.h` |
| Files of gas and of fields of fire, graphs with volumes | `records.fdg`, `volume_records.fdg`, `effect_branches.fdg`, `field_presets.fdg` | `SpectraFunctionalAsset.h`, `SpectraFunctionalGraph.h`, `SpectraFunctionalPresets.h`, most of `SpectraVolumeAsset.h`, `SpectraVolumeGraph.h`, `SpectraVolumetricParticleGraph.h` |
| Gas in a box of cells on the processor | `gas_box.fdg`, noise of `engine/compute/shaders/flames.fdg` | `GasGrid` in `SpectraVolumeGrid.h` |
| Particles: built-in forms and pictures | `fx_shapes.fdg` | `FxMeshes.cpp`, the pictures in `FxNoise.h` |
| Particles: effects as rows of numbers | `fx_table.fdg` | the curves and tables that `ParticleSystem.cpp` prepared |
| Particles: births, forms, bursts, rates | `fx_spawn.fdg` | `FxEmit.cpp` |
| Particles: steps, noise, forces, collisions, triggers, trails | `fx_step.fdg`, `fx_world.fdg` | the steps in `ParticleSystem.cpp`, `FxNoise.h`, `SpectraStaticSphereCollision.h` |
| Particles: drawing (corners of pictures, trails, ribbons, meshes; order; lights) | `fx_draw.fdg` | the calculations in `FxRender.cpp` |
| 2D skeletons: reading JSON and atlases | `spine_rig.fdg` | `SpineData.cpp`, `SpineData.h` |
| 2D skeletons: pose, constraints, paths, clipping, triangles | `spine_pose.fdg` | the calculations in `SpineSkeleton.cpp` |
| 2D skeletons: animations, mixes, queues, events | `spine_play.fdg` | `AnimationState` in `SpineSkeleton.cpp` |
| Gestures over regions of a map | `region_swipe.fdg` | the rules in `RegionSwipe.h` |
| Keyboard on the screen | `ui_keyboard.fdg` | `fledge/KeyboardFile.cpp` |
| A hero led directly: settings, sticks, help with aiming, buttons | `hero_controls.fdg` | the rules in `DirectControls.cpp` |
| Plants of planets | `planet_plants.fdg` | the growing in `GamePlanetFlora.cpp` |
| Paint on the ground, owners, shores of painted cells | `paint_field.fdg` | the loops in `GamePaintLayers.cpp` |
| Sprites in the world: descriptions, places, shadows, picking | `sprite_file.fdg`, `sprite_lay.fdg` | `GameSpriteShadow.cpp`, the calculations in `GameSprites.cpp` |
| Fields over the map: looks, pictures, particles, the sheet | `field_sheet.fdg` | the loops in `GameFieldView.cpp` |
| When and where elements of help are seen, texts of events, labels | `overlay_rules.fdg` | the rules in `GameOverlays.cpp` |
| Which sound belongs to what happened, music of a fight | `game_sounds.fdg` | the tables and rules in `GameAudio.cpp` |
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
| Effect from a `Json` that is there | 57 us | 74 us |
| Effect to `Json` | 99 us | 74 us |
| One move of a finger | 31 ns | 50 ns |
| Pictures of particles, once at start | 0.36 ms | 0.26 ms |
| Form of a particle, once at start | 0.3 to 4.2 us | 0.2 to 2.4 us |

These numbers are with the cheaper calls of chromealex/fledge PR 89. A move of a finger is slower by the call itself; the memory of the
finger is one row for that reason. An effect from a `Json` is slower because it becomes a text first. Only the editor has a `Json`; the game
reads files, and graphs give a text.

Differences in the descriptions of effects: a number with an exponent is taken (before, it threw), a limit of a million is written
`1000000` in a fault and not `1e+06`, and faults of shader graphs, particle programs and files of distances come after the others.

### Graphs of effects

170000 graphs of a random generator, about 60 % of them with faults, gave the same effect or the same errors as the C++. From a `Json` of a graph to
the effect it takes 0.69 of the time for the examples in `examples/spectrafx` (930 us before, 637 now for all): 0.37 with functions, 0.71 to
0.84 for most. Only the refusal of a graph that the C++ refused at its first key is slower, 6 to 33 us, because the graph is read as a whole.

Differences: a function may stand in the arguments of a call of itself, `twice(twice(x))`, which the C++ took for a recursion; a number with an
exponent is taken, where the C++ threw. The memory of a graph's values is one map by node and age, as before, so shared values are
calculated once.

The list of nodes and 300000 random steps of the editor were the same too. A step takes 21 us instead of 4, because the graph goes over as
a text; what a person does then compiles the graph, and that saves more. Only a node that is no object differs: it cannot be edited.

### Steps of particles

Random effects of two kinds, simple ones and ones with every module, ran in the old C++ and in Fledge: all numbers of all particles are equal
in every bit, with one exception, the noise. It is scaled once at the end and not at each of eight corners, which moves the last bit; against
the old C++ with this one line changed it is equal too.

Nanoseconds for a particle and a step, the best of 36 runs, old and new in turns, with the cheaper calls of chromealex/fledge PR 89. The
ratio of large effects moves by 0.1 from run to run:

| Effect, particles | Before | Now | Ratio |
| --- | --- | --- | --- |
| arcane_portal, 10163 | 46.2 | 47.6 | 1.03 |
| campfire, 1738 | 90.4 | 95.1 | 1.05 |
| fireflies, 892 | 89.1 | 87.2 | 0.98 |
| explosion_big, 630 | 9.6 | 9.2 | 0.96 |
| arcane_motes, 530 | 81.6 | 80.7 | 0.99 |
| floor_mist, 412 | 15.6 | 12.2 | 0.78 |
| fire_smoke, 276 | 10.2 | 11.7 | 1.15 |
| explosion, 204 | 10.1 | 9.3 | 0.92 |
| level_up, 141 | 9.7 | 7.5 | 0.77 |
| build_dust, 98 | 9.0 | 6.8 | 0.76 |
| death_puff, 34 | 10.6 | 9.8 | 0.93 |
| display, 28 | 13.9 | 17.0 | 1.22 |
| linear, 28 | 13.8 | 17.0 | 1.23 |
| hit_spark, 11 | 16.0 | 23.3 | 1.45 |
| arrow_hit, 9 | 14.9 | 19.2 | 1.29 |
| unit_ready, 4 | 22.5 | 36.3 | 1.61 |
| all together | | | 1.02 to 1.08 |
| 25 random simple effects | | | 1.05 |
| 30 random effects with every module | 363 | 337 | 0.93 |

Slower are the fire with smoke, which has many plays with few particles each, and a world with fewer than 30 particles in all, where a step
costs 0.07 to 0.1 us more: that is the call itself with its 21 rows. It goes when what calls it is in Fledge.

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

### Volumes

One table of `volume_records.fdg` says for each field its range, its usual value and its place in the C++ struct; reading, writing and checking go by it.
That is why the structs have only fields of 4 bytes now. 128000 random documents of gas, fields and graphs, most with something wrong, were taken or
refused as by the C++ and gave the same numbers. A number like `1e30` in the version of a graph is an error now, before it threw. Errors name the place
in the document. The presets are calculated with 64 bits, so some numbers differ in the last place (4.67, not 4.6699996).

The gas of 300 random boxes after 12 ticks differs from the C++ by at most 0.00003, 9000 rays by at most 0.0000002. `gas_box.fdg` shares its noise with
the shaders: `engine/fledge/flames.fdg` is a link to the module of the shader, which works for modules without entry points.

| What | Before | Now, GCC | Now to before with Clang |
| --- | --- | --- | --- |
| a tick, 32 cells wide | 4.22 ms | 4.17 ms | 0.58 |
| a tick, 64 cells wide | 33.0 ms | 32.4 ms | 0.58 |
| a ray, 64 cells wide | 25.5 us | 6.5 us | 0.33 |
| graph with fire, smoke and particles | 221 us | 224 us | |
| graph with a trail of smoke | 22.1 us | 20.9 us | |
| reading a field of fire | 268 us | 92 us | |
| writing a field of fire | 245 us | 268 us | |
| reading a file of gas | 4.8 us | 10.3 us | |
| `valid()` of the box, the look, a source | 28, 13, 10 ns | 63, 54, 55 ns | |

Still slower: a file of gas alone, as the JSON of C++ is written and read once more on the way and the table is made for each file; and `valid()`,
which is the price of a call. [Fledge PR 89](https://github.com/chromealex/fledge/pull/89) lowers it to a third.

### Fields of fire and smoke

The picture and the processor use the same code now: `flames.fdg` for the shapes, the wind and the light that comes out, `flame_rays.fdg` for the steps
of a ray. C++ had a second copy of both. 5000 random fields, whole and spoiled, gave the same packed rows, cells, batches, tiles, plans, qualities and scenes
as the C++ (36.5 million numbers, at most 0.000004 apart); samples and rays differ by at most 0.001, as the noise of the shader is used now. The plan of a ray in 16
pieces follows the shader where the C++ left out how far the parts go in x and z.

All words of a record are compared with their limits as whole numbers, several at once: `valid()` of a field takes 290 ns, before 640 ns.

| What, the `fire` preset | Before | Now | Ratio |
| --- | --- | --- | --- |
| packing a field for a picture | 1.28 us | 0.95 us | 0.74 |
| four fields in one box | 6.4 us | 5.3 us | 0.82 |
| what is at a place | 850 ns | 753 ns | 0.89 |
| a ray, 64 steps with light | 77.3 us | 62.4 us | 0.81 |
| tiles of the screen for four fields | 610 ns | 526 ns | 0.86 |
| the grid of cells | 540 ns | 493 ns | 0.91 |
| a scene of 4096 fields, the camera moves | 280 us | 72 us | 0.26 |
| the same, time goes on | 6.63 ms | 1.81 ms | 0.27 |
| size on the screen | 33 ns | 52 ns | 1.6 |
| quality for a size | 5 ns | 37 ns | |

Effects out of sight are put in order only if there is room left for them. With Clang the ratios are 0.26 to 1.06.

The last two are the price of one call each, for each field and picture; [Fledge PR 89](https://github.com/chromealex/fledge/pull/89) lowers it.

### Volumes of distances and little clouds

`distance_lattice.fdg` has the lattice (`fx_step.fdg` and the gas use it too), `volume_files.fdg` the files SDFB and SPVT and the bricks for
the GPU. 3000 random and damaged volumes and files gave the same bytes, numbers and messages. Milliseconds, 64 samples a side:

| Work | Before | Now, GCC | Ratio | Ratio with Clang |
| --- | --- | --- | --- | --- |
| check the values | 0.23 | 0.06 | 0.26 | 0.19 |
| cells of gas in a wall | 3.13 | 1.75 | 0.56 | 0.65 |
| write SDFB | 4.47 | 3.08 | 0.69 | 0.44 |
| read SDFB | 3.03 | 2.05 | 0.68 | 0.47 |
| as JSON, 16 a side | 0.55 | 0.37 | 0.68 | 0.66 |
| write SPVT | 2.46 | 1.06 | 0.43 | 0.28 |
| read SPVT | 2.16 | 0.72 | 0.33 | 0.27 |
| bricks | 1.53 | 0.69 | 0.45 | 0.74 |

`digests.crc32` takes eight bytes at a time now, for all who use it.

### Files with the state of particles

`checkpoint_files.fdg` writes, checks and reads SPFX (to look for faults), SPFR (to go on from) and SPFT (a moment of a preview), and makes the
report and the archive for a report of a fault. 2700 random states, sound and spoiled, and their damaged files gave the same bytes, counts and
answers. One difference: a number with a point in the report has the fewest digits that name it, so `0.1`, not `0.100000001`.
Microseconds, 4096 slots:

| Work | Before | Now, GCC | Ratio | Ratio with Clang |
| --- | --- | --- | --- | --- |
| check the owned slots | 65.6 | 51.4 | 0.78 | 0.89 |
| write SPFX | 1308 | 1082 | 0.83 | 0.73 |
| inspect, reports, archive | 1177 | 407 | 0.35 | 0.30 |
| write SPFR | 1614 | 1164 | 0.72 | 0.67 |
| read SPFR | 1246 | 635 | 0.51 | 0.46 |
| write SPFT | 1163 | 482 | 0.41 | 0.27 |
| read SPFT | 1187 | 344 | 0.29 | 0.25 |

### Fog of war

`fog_look.fdg` has the named looks, reads the block `fogOfWar` of a game and packs a look for the shaders. `fog_field.fdg` fades and blurs the cells,
and makes the sheet over the map. `VisibilityLook` is the row itself: C++ gives its memory. 38000 checks of random looks, fields and maps gave the same
bytes, with GCC and with Clang. Microseconds, 256 by 256 cells:

| Work | Before | Now, GCC | Ratio | Ratio with Clang |
| --- | --- | --- | --- | --- |
| nothing changed | 39.7 | 10.7 | 0.27 | 0.45 |
| fade and blur | 504 | 216 | 0.43 | 0.50 |
| fade | 295 | 56.3 | 0.19 | 0.24 |
| sheet | 1544 | 767 | 0.50 | 0.83 |
| read a look | 1.20 | 1.48 | 1.24 | not measured |

A look is read once when a game starts. Its 0.3 us more are the rows that carry the values from the C++ `Json` to Fledge; they go when `Json` does.

### Graphs of cues and files of emitters

`cue_graph.fdg` checks graphs of cues, sends cues through them, changes, reads and writes them, and orders waiting cues. `emitter_files.fdg` reads
the stages of an emitter and emitters on the GPU. Both take their fields from `asset_fields.fdg`. 180000 checks of random graphs, files and
queues, a third of them broken, gave the same results and the same reasons, with one difference: a graph with `"version": 1e3` is refused for its version, not for the exponent. Microseconds:

| Work | Before | Now, GCC | Ratio |
| --- | --- | --- | --- |
| a cue through 7 nodes | 0.139 | 0.081 | 0.58 |
| order 256 of 1024 cues, some with keys | 63.7 | 21.5 | 0.34 |
| order 256 of 1024 cues without keys | 44.0 | 21.0 | 0.48 |
| text of a graph | 4.69 | 3.63 | 0.78 |
| text of an emitter's stages | 1.78 | 1.45 | 0.81 |
| text of an emitter on the GPU | 5.34 | 3.19 | 0.60 |
| the same three from a `Json` | 2.30, 0.88, 3.24 | 2.47, 0.92, 2.27 | 1.07, 1.06, 0.70 |
| write a graph as a `Json` | 3.09 | 3.62 | 1.17 |
| 10 changes of a graph | 0.777 | 0.789 | 1.02 |
| check the stages of an emitter | 0.017 | 0.032 | 1.9 |

A third of writing is Fledge, the rest reads the text into the C++ `Json` again. Checking stages is one call of 15 ns when an emitter is defined.
With Clang, before the last changes: a cue 0.99, the orders 0.34 and 0.39; the files were 0.83 to 1.4 from a `Json`, texts are not measured.

### Emitters on the GPU

`gpu_particles.fdg` tells which particles are born in a step and moves the particles on the CPU where there are no compute shaders. The step itself is
`engine/compute/shaders/particle_move.fdg`, one module for the shader and the CPU, in place of a copy in C++. `effect_budget.fdg` lowers births by the time of the
GPU and weighs cues for the camera, `effect_routes.fdg` reads `fx/gpu/routes.json`. 36080 random and broken inputs gave the same results; only a priority number between
one and ten million is refused with other words ("out of range"). Nanoseconds, GCC, the calls of the pinned Fledge and with those of
[Fledge PR 89](https://github.com/chromealex/fledge/pull/89):

| Work | Before | Now, ratio | With PR 89, ratio |
| --- | --- | --- | --- |
| move 4096 particles | 15473 | 0.73 | 0.76 |
| pack 4096 | 10488 | 0.73 | 0.73 |
| sort and pack 4096 | 244693 | 0.41 | 0.41 |
| read the routes | 3115 | 0.86 | 0.81 |
| births, 10 in a step | 62 | 1.99 | 1.45 |
| births on a disc | 217 | 1.31 | 1.20 |
| a step without births | 11 | 5.6 | 3.1 |
| weight of a cue | 21 | 1.85 | 1.18 |
| time of a frame | 5 | 5.8 | 3.3 |
| share by distance | 1.5 | 12.8 | 5.5 |

The last ones are the price of a call, 6 to 23 ns with PR 89, once for an emitter in a frame; a birth costs what it did. They still have to become faster.

### The loading screen

`splash_file.fdg` reads the block "splash" of game.json and decides which screen a project gets, `splash_play.fdg` tells which pictures stand where at a time,
the engine's own mark too. 4800 random blocks, a third of them broken, gave the same screens, pictures and reasons. Nanoseconds, GCC, the calls of the pinned Fledge:

| Work | Before | Now | Ratio |
| --- | --- | --- | --- |
| choose the block | 1187 | 712 | 0.60 |
| read the block | 3074 | 3606 | 1.17 |
| three layers at a time | 79 | 118 | 1.50 |
| the engine's mark at a time | 87 | 130 | 1.49 |
| least time | 2 | 25 | 11 |
| bytes of a colour | 9 | 20 | 2.3 |

What is slower is the price of a call, about 20 ns with the pinned Fledge, once or twice in a frame of the loading screen.

### The ground of a map

`view_ground.fdg` makes the triangles and colours of the ground from its levels or corner heights, `view_ground_fine.fdg` those of a fine surface,
`view_water.fdg` finds the lakes and makes their surface, `view_cells.fdg` paints cells, fog, snow, ice and seasons. `ViewGround.h` is the C++ side.
The noise is one module, `smooth_noise.fdg`: the brush for terrain on the graphics card (`terrain_brush.fdg`) and the processor take the same.

6000 random maps (levels and corner heights, ramps, water, rocks, floods, fine surfaces, brushes) gave the same bytes for triangles, colours, lakes, pictures
and files as the old C++. Microseconds for a map of 128 x 128 cells, GCC, the pinned Fledge:

| Work | Before | Now | Ratio |
| --- | --- | --- | --- |
| triangles of a piece | 267 | 243 | 0.91 |
| colours and materials of all cells | 261 | 276 | 1.06 |
| fields and creep | 137 | 122 | 0.89 |
| sight | 11.9 | 3.4 | 0.29 |
| heights as a picture | 720 | 664 | 0.92 |
| lakes | 1708 | 258 | 0.15 |
| surface of the lakes | 1064 | 633 | 0.59 |
| snow and ice | 105 | 107 | 1.02 |
| all fine samples | 30401 | 15548 | 0.51 |
| fine samples of a part | 284 | 162 | 0.57 |
| fine surface in another scale | 84 | 43 | 0.51 |
| fine surface to a file and back | 2036 | 2245 | 1.04-1.10 |
| pictures of a fine surface | 26374 | 17741 | 0.67 |
| triangles of a fine piece | 208 | 156 | 0.75 |
| what differs between two fine surfaces | 454 | 277 | 0.61 |

Still in C++: single questions for the height at a place (`GameTerrainSurface.h`, `DetailSurface::at`), which game code asks one by one, and the drawing.

### The ground of planets

`view_planet.fdg` holds the ground of a planet: heights on the six faces of a sphere, the fine ground between them with its hills and craters, rays, colours,
the triangles of a piece, the picture of the relief and the smoothing of the fog over the edges of faces. `ViewPlanet.h` is the C++ side, `PlanetSurface`
keeps the memory. The small map asks the same code for the cell under a pixel, no longer through a call back into C++ for each pixel.

Random planets in 2600 checks (1 to 20 cells on a side, up to 4 points for a cell, own heights, changed areas) gave the same bytes as the old C++ in everything.
Microseconds, 48 cells on a side of a face, 4 points for a cell, GCC, the pinned Fledge:

| Work | Before | Now | Ratio |
| --- | --- | --- | --- |
| corners, once for a planet | 5374 | 4358 | 0.81 |
| fine ground, once for a planet | 85508 | 64056 | 0.75 |
| corners changed | 443 | 331 | 0.75 |
| fine ground after that | 9150 | 6717 | 0.73 |
| fine heights of the editor | 4740 | 4469 | 0.94 |
| 200 rays and normals | 341 | 321 | 0.94 |
| triangles of a piece | 44 | 19 | 0.42 |
| triangles of a piece, only cells | 19.4 | 20.3 | 1.05 |
| picture of the relief of a face | 583 | 654 | 1.12 |
| fog of three planets | 210 | 170 | 0.81 |
| 800 single questions about a place | 70 | 125 | 1.79 |

A single question costs about 70 ns more, the price of a call; with [Fledge PR 89](https://github.com/chromealex/fledge/pull/89) it falls. The camera asks a few in a frame.
The fine ground is faster because craters around a place are kept for the points next to it.

### Marks on the ground

`view_marks.fdg` makes what `GameGroundFx` draws on a flat map: the land of owners with its borders, floors of rooms, rock that can be dug with veins and gems,
marks to dig, roads and concrete, and it keeps what a player has seen of them. `view_orb_marks.fdg` does the same on planets for `GamePlanetGroundFx`, and
`view_ways.fdg` the paths between buildings on both. `ViewMarks.h` is the C++ side. The classes in C++ keep the memory, the meshes of the GPU and the order of a frame.

19 kinds of work on 300 random maps and pairs of planets gave the same result as the old C++: the same points, triangles and colours, on planets and for paths
up to 0.00006 beside the old place, because a height is now read by the place on a face and not by a direction. Microseconds, GCC, the pinned Fledge:

| Work | Before | Now | Ratio |
| --- | --- | --- | --- |
| land of owners, a piece of 32 x 32 cells | 80.81 | 26.37 | 0.33 |
| the same with a round outline, three owners | 1.462e+04 | 2827 | 0.19 |
| rock with veins and gems | 464.6 | 301.2 | 0.65 |
| marks to dig | 45.48 | 13.79 | 0.30 |
| roads | 70.78 | 23.72 | 0.34 |
| concrete | 57.4 | 19.04 | 0.33 |
| paths between buildings, all of a map | 61.63 | 50.44 | 0.82 |
| how far marked cells are dug | 4.82 | 4.17 | 0.87 |
| what a player sees, 4096 cells | 22.17 | 21.33 | 0.96 |
| land of owners grows and shrinks, 4096 cells | 45.19 | 38.2 | 0.85 |
| pieces in the picture, 256 x 256 cells | 1.11 | 0.98 | 0.88 |
| two pictures of stones and soil | 1192 | 349.4 | 0.29 |
| a new map | 6.29 | 5.04 | 0.80 |
| planet: land of owners | 414.9 | 100.4 | 0.24 |
| planet: rock | 1426 | 494.1 | 0.35 |
| planet: marks to dig | 523.1 | 114.1 | 0.22 |
| planet: roads | 80.31 | 20.28 | 0.25 |
| planet: paths, all of two bodies | 455.2 | 262.8 | 0.58 |
| planet: what a player sees, 49152 cells | 320.6 | 249.3 | 0.78 |

A round outline is much faster because the shares of cells are smoothed once for a piece and not once for each point.

### Shores and water of a map

`view_shores.fdg` makes the banks of straits, rivers and seas from their lines, finds the cells under water and under cliffs and chooses shores where nobody has
drawn one. `view_shore_mesh.fdg` makes quays, cliffs, beaches, their things and the foam as triangles with smooth normals and tangents, and the pictures of
their materials. `ViewShores.h` is the C++ side, used by `GameWater.cpp` and `GameShoreView.cpp`. `tile_noise.fdg` is shared with the pictures of roads.

1400 checks on 200 random maps gave the same numbers as the old C++, to the last digit. One mistake of it is gone: posts, lamps and other things of a shore
drawn longer than its bank all stood in the corner of the map; now they are left out. Microseconds, GCC, the pinned Fledge, a map of 256 x 256 cells:

| Work | Before | Now | Ratio |
| --- | --- | --- | --- |
| banks | 56.9 | 35.6 | 0.63 |
| cells under water | 901 | 864 | 0.96 |
| cells under cliffs | 64.6 | 53.6 | 0.83 |
| choosing shores | 247 | 168 | 0.68 |
| triangles of all shores | 26214 | 16784 | 0.64 |
| a picture of a material | 15562 | 10325 | 0.66 |
| the height of a cliff at one place | 0.014 | 0.025 | 1.77 |

The last one is the price of the call; no code of the engine asks for single heights any more. 
### Descriptions of the ground, shores and planets

`terrain_look.fdg` reads the block `terrain`, `mark_look.fdg` its marks (territory, digging, lanes, roads, concrete), `shore_types.fdg` reads and writes
`shoreTypes` and `waterNetwork`, `planet_file.fdg` the block `world` of a map. All ask through `view_fields.fdg`, as the fog of war does now too.
The C++ sides are `TerrainLook.cpp`, `MarkLook.cpp`, `WaterFile.cpp` and `PlanetFile.cpp` in `engine/view/fledge`; a document goes over as `JsonRows`.

- 45000 random descriptions, many of them with values of a wrong kind, gave the same numbers, texts, warnings and errors as the old C++.
- A look may now use numbers with an exponent; before, one such number in the rules dropped the rest of the look of the marks.
- Which value of a name that stands twice in one look counts is not said.
- A row of a list or an object knows the row after it (`to` in `TextSpot`), so readers skip what they do not need; `JsonRows` no longer fills its memory first.

Microseconds, the best of 75 runs, GCC on Linux; in brackets the ratio with Clang:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| three planets with 64 cells on an edge | 849 | 811 | 0.95 (1.20) |
| heights of a planet's own relief, reading | 35.5 | 36.4 | 1.03 (1.5) |
| the same, writing | 333 | 37.8 | 0.11 (0.12) |
| painted layers of 256 x 256 cells | 34.6 | 19.6 | 0.57 (1.20) |
| writing `waterNetwork` | 15.5 | 9.2 | 0.60 (0.57) |
| reading it | 2.68 | 2.82 | 1.05 (1.13) |
| two blocks `terrain` | 4.24 | 4.63 | 1.09 (1.60) |
| marks of two blocks, with the parser | 17.4 | 19.1 | 1.10 (1.12) |
| kinds of shores | 1.44 | 1.80 | 1.25 (1.52) |

The last four run once for a game and are up to 1.3 us slower: about 1 us is the way of the document from `Json` to rows, which goes away with `Json` itself.
Measure again then, and after the calls of Fledge PR 89 are in the pinned compiler.

### Lights of a scene

`scene_lights.fdg` has the lamps of types and maps, the flashes of a fight, day and night, clouds, storms and lightning; `SceneLights.cpp` is its C++ side.
`GameLights.cpp` keeps what asks the view: which events flash, shadows under units, what is seen. The lamps of a picture are made in one call.

7800 random games (types, lighting of the game and of the map, lamps, 18 pictures each) looked the same as with the old C++ to the fifth digit, but for one
thing: `"contactShape": null` now counts as not said. Colours must be lists of three numbers; an object there used to mean black.

Microseconds, GCC on Linux; in brackets the ratio with Clang:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| 2000 lamps of a picture | 125 | 84.8 | 0.68 (0.68) |
| 10 lamps | 0.31 | 0.28 | 0.91 (0.95) |
| reading 200 lamps of a map | 188 | 170 | 0.91 (1.07) |
| reading the lights of 60 types | 73.6 | 104 | 1.41 (2.0) |
| the lighting of a game and a map | 1.77 | 2.30 | 1.30 (1.6) |
| the sky of a picture | 0.074 | 0.138 | 1.86 (2.5) |

The three slower ones: two run once for a map and pay for the way from `Json` to rows, the third pays 0.06 us a picture for the call. To be measured again with the
calls of Fledge PR 89.

### How units look and move

`unit_look.fdg` reads the "view" of a type: sizes and colours, the clips for each kind of action, motions without clips, and what is fastened to the nodes of
a model. `UnitLook.cpp` gives it only the members that it asks for and finds nodes, clips and resources for it; `GameLook.cpp` keeps the loading of models.
120000 random descriptions gave the same looks and warnings as the old C++, but for two things: a weapon whose model is missing is still checked, so its other
faults are told too, and a clip without a name is listed among those that a model has.

`unit_motion.fdg` is a frame of one object: turning, speed, state, which clips play, their times (`pose_play.fdg`) and the events of clips. One call does it,
`UnitMotion.cpp`; with a graph the way comes first and the clips do not play. The state of an object is the memory of Fledge (`GameView::MotionState`).
8000 random objects of 200 frames each, with events, scripts and weapons, came out the same in every bit as with the old C++.

| Microseconds for an object and frame | C++ before the port | Fledge | Ratio |
| --- | --- | --- | --- |
| without clips | 0.034 | 0.084 | 2.4, to do |
| walks, two clips mixed | 0.087 | 0.167 | 1.9, to do |
| walks, with events of clips | 0.108 | 0.225 | 2.1, to do |

Objects that stand still and have no clips never get there. To make it faster: one call for all objects of a frame.

Microseconds for a type with everything, GCC on Linux; types are read once:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| sizes and colours | 1.43 | 1.50 | 1.05 |
| clips | 1.50 | 2.39 | 1.59, to do |
| motions | 2.41 | 1.85 | 0.77 |
| what is fastened | 2.45 | 2.92 | 1.19, to do |
| clips found by their names | 5.31 | 4.15 | 0.78 |

### Elements that help a player

`overlay_look.fdg` reads the descriptions of rings, grids, lines, bars and labels (block "overlays"), lays the lists of a game over those that every
game has, checks a list for the editor and reads the colours of the players; `overlay_texts.fdg` has the usual and the ready descriptions.
`OverlayFile.cpp` is their C++ side, without a GPU, so the editor core uses it too. The structs in `GameOverlayData.h` whose names end with Row are the memory
of Fledge field by field.

27000 random pairs of lists, a third of them spoiled, gave the same definitions, merged documents and messages as the old C++, but for one thing: an
"order" with an exponent (`1e3`) now says which element it belongs to.

Microseconds, GCC on Linux; in brackets the ratio with Clang:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| the usual elements | 23.6 | 19.4 | 0.82 (0.95) |
| a game with five of its own | 32.5 | 27.1 | 0.83 (0.98) |
| checking a list | 10.9 | 3.5 | 0.32 (0.20) |
| one element | 1.70 | 1.46 | 0.86 (1.16) |
| a ring with nothing else said | 0.33 | 0.42 | 1.28 (1.9) |
| colours of the players | 0.26 | 0.32 | 1.22 (1.2) |
| laying a list over another | 1.16 | 3.05 | 2.6 (3.4) |

The last one is an edit in the editor: 2 us more, for the way from `Json` to rows and back.

`overlay_draw.fdg` makes the pictures: triangles and lines of the ground, what lies on the screen, the plan of the editor, and what is so about a cell.
`OverlayShapes.h` is its C++ side. `GameOverlays` says which elements stand where, calls once for all of the ground and once for the screen, and gives the
corners, some hundred at a time, to the renderer or to its own buffer. 11500 random scenes gave the same corners, marks of the minimap, calls of ImGui, plans and
answers about cells as the old C++, in every bit.

Microseconds for a frame with such an element, with a made-up ground of two waves; in brackets the ratio with Clang:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| 40 units with rings and bars | 150 | 123 | 0.82 (0.89) |
| a ring on the ground | 4.00 | 3.22 | 0.81 (0.91) |
| a filled ring | 26.8 | 15.7 | 0.59 (0.62) |
| a grid around a building | 62.4 | 53.0 | 0.85 (0.83) |
| borders of the players | 337 | 295 | 0.87 (0.89) |
| cells around the cursor | 542 | 482 | 0.89 (0.80) |
| a dashed line | 12.2 | 11.2 | 0.92 (1.06) |
| a filled rectangle above all | 10.1 | 4.6 | 0.46 (0.73) |
| the bar of one unit and nothing else | 0.12 | 0.25 | 2.1 (2.4) |

A filled place asks for the height of each corner once, the old code did it up to four times. One bar alone pays 0.13 us for the call.

`overlay_rules.fdg` says when an element is seen and where it stands: conditions and filters of units, fading in and out, what happened in the game as
texts that rise, and the words of labels. `GameOverlays` looks up units, areas and orders in the world of the game and hands them over as rows
(`view/game/fledge/OverlayRules.h`). A condition is a row that stands before its parts. What a death gave is counted in 1/65536, also in a game that
calculates with real numbers. 3500 random games of 25 frames, with all kinds of anchors, conditions,
events and labels, gave the same places, texts and words in every bit; units with statuses, orders and variables are covered by the tests of the engine.

A frame of 200 objects with 12 elements takes 2.45 us in C++ and 5.12 us in Fledge to prepare, 2.18 and 6.76 us for the places and words, 0.08 and
0.35 us for the bars on the screen: to do, most of it is the price of the calls and of the rows.

### What a player does with fingers and sticks

Written first, sped up at the end of the port: "to do" marks what is slower than the old C++.

- Gestures over regions (`region_swipe.fdg`, `view/game/RegionSwipe.h`): 30000 random maps, 70.6 million numbers, all equal in every bit.
- The keyboard on the screen (`ui_keyboard.fdg`): 20000 random files with 30 actions each, all answers equal.
- A hero that is led directly (`hero_controls.fdg`, `view/fledge/HeroControls.cpp`): settings, sticks, help with aiming and the pictures of the
  buttons. 3000 random files with 60 steps of fingers, sticks and keys each: all bytes equal.

Microseconds, on a map of 48 x 32 cells with 300 units:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| regions of the map | 16.5 | 12.9 | 0.78 |
| regions that may be reached | 29.0 | 48.0 | 1.66, to do |
| what a gesture will do | 51.0 | 57.7 | 1.13, to do |
| its arrows | 16.4 | 15.9 | 0.97 |
| the place of a flag | 1.82 | 1.39 | 0.77 |
| one press of a key of the keyboard | 1.62 | 9.79 | 6.0, to do: the rows of the file are read for each press |
| reading `directControl` | 1.92 | 1.97 | 1.03 |
| a finger moves | 0.010 | 0.028 | 2.7, to do: the price of one call |
| a frame of the hero with 6 targets | 0.187 | 0.333 | 1.78, to do |
| the pictures of sticks and 4 buttons | 22.1 | 27.4 | 1.24, to do |

### Paint, sprites and plants of the view

- Who owns the ground, painted cells and their shore (`paint_field.fdg`, `view/game/GamePaintLayers.cpp`). 3000 random maps, all cells, corners and
  colours equal in every bit.
- Sprites that stand in the world (`sprite_file.fdg`, `sprite_lay.fdg`, `view/game/GameSprites.cpp`): the block `sprite`, the picture of the sheet,
  corners, decals cut from the ground, what casts, dark spots, nets that bend a picture, and picking. 3000 random scenes, all corners, casters
  and answers equal in every bit.
- Plants of planets (`planet_plants.fdg`, `GamePlanetFlora.cpp`): 1500 random worlds, all plants equal in every bit. A body with 4, 16 and 64 cells
  along a side takes 0.74, 0.78 and 0.81 of the time of the old C++.

- Fields over the map, such as heat, water and gas (`field_sheet.fdg`, `view/game/GameFieldView.cpp`): their looks, the picture of each one, the places
  of its particles and the sheet over the ground. 4000 random maps, all bytes equal.

Microseconds:

| | C++ | Fledge | Ratio |
| --- | --- | --- | --- |
| painted cells | 118 | 309 | 2.6, to do |
| the marks of their shore | 106 | 81 | 0.77 |
| the shore | 2589 | 2720 | 1.05 |
| cells that are known already | 78 | 112 | 1.44, to do |
| owners, which fade | 767 | 1222 | 1.59, to do |
| the fading alone | 204 | 366 | 1.79, to do |
| marks of the ground | 80 | 81 | 1.02 |
| one sprite | 2.13 | 2.24 | 1.05 |
| the picture of a field of 128 x 128 | 214 | 229 | 1.07 |
| the places of its particles | 184 | 172 | 0.94 |
| the sheet over 128 x 128 cells | 556 | 917 | 1.65, to do |
| reading 100 looks | 60.3 | 69.4 | 1.15 |
### Sounds of a game

`game_sounds.fdg` reads which sounds `audio.json` gives to units, weapons, abilities and moments, and answers what is heard for an event, an order, a
click, the same unit chosen again and again, a fight that comes and goes, and where the ear of a camera is. `view/game/fledge/GameSounds.h` is its C++
side; `GameAudio` looks up the units and plays. 5000 random files with 300 events each: the same tables, warnings
and sounds. Reading a file takes 11.5 us, before 9.3 (1.23, to do).

### Gas, volumes and particles on the graphics card

They speak to the card through `gpu.fdg` and `gpu_draw.fdg` and keep their state on the Fledge side; the C++ headers only pass calls on.

- `gas_gpu.fdg` is the gas of effects (C++ side `engine/fx/fledge/GpuGas.cpp`).
- `particle_pool.fdg` holds the particles of an emitter: making, steps, births, removal, the processor's twin (`GpuPool.cpp`). It is an object with state.
- `particle_draw.fdg` sorts them by depth, packs the living ones and draws spots and crystals (`ParticleDraw.cpp`).

- `graph_cloud.fdg` holds the particles of a graph (`ComputeParticles`): births, steps, deaths, growing and shrinking room, sorting, drawing, taking
  their state out and putting it back (`GraphParticles.cpp`). An object with state as well. Still C++ there: the checks of a description, the way back to
  the processor, and reads that end in a function of the caller. They go with the pool of emitters and the particle system.

How it was compared: the old and the new code ran the same random scenarios on a device that only writes down each call, with all bytes given
to it, and that refuses one call at a random moment. The records and answers were equal in 9000 scenarios of gas and volumes, 91,500 of
particles, 60,000 of sorting, packing and drawing and 4,700 (60 operations each) of the particles of a graph. The time with such a device, as a ratio
to the old: 1.0, 1.03, 1.15 (to do) and 1.04.

Differences: a step of gas that is not ready counts as refused; the numbers of the last step and the direction of view do not outlive
`shutdown`; a birth in particles that are not ready no longer counts as refused; sorting and packing notice a failed dispatch as the step does,
but still go on. Particles of a graph that are made again no longer start with the view of the ones before.

- `graph_pool.fdg` shares clouds between many sources (`GpuPoolWorld`, `GraphPool.cpp`): effects, groups, births by time and way, less births under
  load, looks and programs that change while a source lives, and the reset. 18,000 random scenarios through a device that writes down each call, 3,000 of
  them with groups on the graphics card: no difference, 1.06 times the time (to do). Texts, definitions and the particles of the processor stay C++ until
  their owners move.

- `fx_show.fdg` is the particle system of the processor (`ParticleSystem.h`): which effects there are, their pictures, meshes and batches, plays, looks
  that an editor changes, the camera, and all that goes to the graphics card for the scene, the mask of what moves and the finished picture. It holds
  the memory of the particles itself now; before, C++ held it and gave it with every call. C++ keeps names, files and definitions of effects, the
  texts of shaders and graphs and the questions about the world, in `ParticleSystem.cpp`.
  Differences: `reloadAll` gives the pipelines back that show particles on the finished picture (they stayed for good before); a graphics card that
  refuses a shader at the start gets the others back; an effect that was called for and replaced by one with fewer calls before it started is left
  out (that read past the end of a list). More than 5,000 random scenarios, no other difference, 1.1 times the time (to do).

- `fx_cues.fdg` starts effects for ticks of the game and for what they hang on (`SpectraCueScheduler.h`, `CueScheduler.cpp`): each tick once, budgets of a
  tick, a picture and what lasts, what goes when the game goes back in time. C++ keeps the names. 4,500 random scenarios: no difference.

- `fx_backend.fdg` chooses what moves the particles of an emitter (`SpectraFxExecutionPolicy.h`); `fx_emitter.fdg` is one emitter of the graphics card
  (`SpectraFxHybridEmitter.h`, `GpuEmitter.cpp`): births, order of what is seen through, dead particles left out, hits on the ground, distance, the twin
  on the processor, and the effect that goes on when the graphics card fails; `fx_arena.fdg` is one pool that many emitters share
  (`SpectraFxGpuSharedArena.h`, `GpuArena.cpp`). `SpectraFxGpuImpactFeedback.h` is part of the emitter now. C++ keeps names and the calls of the
  particle system.
  Differences: a pool that cannot be made gives its shader back; an emitter that starts again no longer sorts by the camera of the one before, and no
  longer repeats an error of the one before. 2,400 random scenarios with refusals, no other difference, 1.09 times the time (to do); the process has
  the same size after 4,000 and 9,000 frames.

- `fx_playback.fdg` plays the effects of the graphics card for cues (`SpectraFxHybridPlayback.h`, `HybridPlayback.cpp`): with a key or once for a time,
  alone or in pools that alike ones share, bounds of all particles, what goes on when a pool or the graphics card fails, and what waits until the
  graphics card is done with it. C++ owns the emitters and pools, names and settings. 3,300 random scenarios with refusals: no difference, the same time,
  the same size of the process after 9,000 frames.

- `fx_entities.fdg` hangs effects on what a game shows (`SpectraFxEntityEffects.h`, `EntityEffects.cpp`): reads the "spectraFx" blocks of files, merges
  the rules of a kind of thing, starts, moves and ends effects with it and answers its cues. C++ keeps the queue for the graphics card and calls the
  particle system. 15,000 random scenarios (files with mistakes too): no difference, the same size of the process after 3,000 frames,
  1.3 times the time (0.56 us instead of 0.43 us for a thing in a frame, to do).
- What plays a graph (`SpectraGraphRuntime.h`): `engine/fledge/graph_play.fdg` picks the graphics card, the shared world or the processor, keeps the
  numbers of programs and their data sources and plays bursts; `graph_on_card.fdg` says why an effect may not run on the graphics card and writes
  the curves and the fingerprint. 36,000 random scenarios with graphs, effects and refusals (5.6 million lines of a log). One difference: after a
  burst that the backend refused, the statistics of data sources are those of this burst, not of the one before. The text about a wrong slot of a
  parameter no longer names it. The same size after 1.8 million bursts, 1.22 times the time (1.34 us instead of 1.09 us for a burst, a number, a step
  and a drawing, to do).
- What a game tells effects and what effects tell each other is Fledge for games to call, `engine/fledge/fx_signals.fdg` and
  `fx_signal_graphs.fdg`; only tests used the C++ classes, so there is nothing in C++ in front of it:

  | Before | Now |
  | --- | --- |
  | `SpectraFxCommandQueue` | `effect_queue`, `order`, `flush`, `reset` |
  | `SpectraFxCueBridge`, `SpectraFxEventMap`, `SpectraFxSimulationBridge` | `signal_map`, `send`, `from_event` |
  | `SpectraFxEmitterEventRouter` | `echoes`, `link`, `tell`, `answer` |
  | `SpectraFxEmitterRuntime`, `SpectraFxEmitterController`, `SpectraFxEmitterAsset` | `emitters`, `start`, `move`, `stop`, `finish`, `end_all` |
  | `SpectraGpuCueBridge`, `SpectraGpuCueEcsAdapter` | `shots`, `accept`, `fire`, `rewind` |
  | `SpectraFxGraph` with its files, changes and registry | `SignalGraph` (`graph`, `edit`, `read`, `write`, `run`), `SignalGraphs` (`define`, `route`, `dispatch`) |
  | `VfxGraphAssets`, `SpectraFxGraphPlayback`, `SpectraFxGraphCollector` | `EffectGraphs` (`load`, `forget_effect`), `GraphPlayback` (`play`, `prune`, `end_all`) |

  120,000 random scenarios (6.4 million lines of a log), no difference; `Shots`, `EffectGraphs` and `GraphPlayback` have only the tests of the C++,
  written again in Fledge. One change: while an inbox is emptied, signals that come in meanwhile no longer count those already taken against its room.
  `SpectraFxHybridPlayback::publishGpuImpacts` takes a function instead of the router.
- Around the effects of a scene: `fx_inbox.fdg` hands the inbox of `fx_signals.fdg` to C++ (`SpectraFxCueInbox.h`), `fx_surroundings.fdg` has what
  particles hit in the world of a game (distances, a ground, several of them: `SpectraSceneCollision.h`, `SpectraTerrainCollision.h`) and the fields
  that push effects (`SpectraFxAccelerationFields.h`), all through `engine/fx/fledge/Surroundings.cpp`. 50,000 random scenarios with wrong
  numbers, no difference; the same size of the process after millions of calls. To do: a signal in and out takes 0.10 us instead of 0.01, a
  sweep through distances 0.34 instead of 0.11, four fields 0.10 instead of 0.02.
- Pictures of volumes: `volume_pictures.fdg` puts gas, shapes, both or several effects between the camera and a scene, with `volume_draw.fdg` for the
  numbers and the pass, and `volume_times.fdg` leaves less of them when the graphics card takes too long. C++ side `VolumePictures.cpp`,
  `SpectraGpuVolumeRenderer.h` keeps its names without `timingQuality(key)`, which nobody asked for. 960,000 pictures in 24,000 random scenarios (a
  device that refuses, a small account of memory, wrong numbers, times of the card), every call to the device the same. Microseconds for a picture:
  gas 4.4 (4.1 before), shapes 12.0 (12.0), both 12.4 (11.9), four effects 16.2 (15.9).
- Volumes and clouds of particles in a scene: `volume_scene.fdg` decides which begin, go on, follow and end, when they tick and which is drawn first,
  and moves a gas to its place; `shared_spans.fdg` counts the free parts of a page of the graphics card that fields of distances share. C++ sides
  `SceneVolumes.cpp` (`SpectraSceneVolumeWorld.h`, `SpectraSceneVolumetricParticles.h`) and `SharedFields.cpp`
  (`SpectraSharedSdfGpuCache.h`): they hold the grids, the graphs and the buffers. 11,100 random scenarios of 40 to 120 frames with refusals of
  the device and wrong sources, every call to the device the same. Microseconds for a frame: four volumes that follow and tick 52 (56 before),
  four volumes with a picture 70 (72), 16 clouds 21.6 (19.1).
- Programs of particles without an emitter: `program_alone.fdg` has the sources, the places of particles and the pass on the graphics card.
  `kept_files.fdg` keeps files of a project in memory, `graph_library.fdg` puts functions of a library into a graph. C++ sides `ProgramAlone.cpp` and
  `KeptFiles.cpp`. 16,000 random scenarios, no difference. To do: a particle in and out takes 0.17 us instead of 0.01.

Memory: the objects above answer in rounds that free what an operation makes (docs/fledge-in-engine.md, "Objects"). Until stage 40 they did not: a
question to C++ went through a function value, and an object of the graph particles or of the pool grew with each frame. Now questions go through
`engine/fledge/AskDoor.h`, and the process has the same size after 12,000 frames of the pool and 5,000 pictures of the particle system.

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

## What RmlUi draws with

RmlUi stays (owner, 2026-12-29), so what it asks of the engine has a thin side in C++ (`engine/ui/fledge`) that stays too:

- `ui_paint.fdg` behind `Renderer.cpp`: geometry, pictures, scissors and masks, buffers that are used again on GL.
- `ui_font.fdg`, `ui_letters.fdg` behind `Letters.cpp`: fonts, glyphs on sheets, lines of text, effects of RmlUi around letters.
- `ui_linear.fdg` behind `Linear.cpp`: the layer that is blended in linear light.

A line of text only reads what is there; what is missing (a glyph, a pair, an effect) is made before, so that the memory of the object does not grow
with every text. Pictures are still decoded by stb_image, until `engine/atlas` has moved. 1,800 random plays of 150 steps through RmlUi (geometry, pictures, scissors, turns,
fonts, effects, a card that fails) make the same calls of the card and the same lines as the old classes; new is only a message when the pipeline
cannot be made. Such a play takes 1.35 of the time: nearly all of it is a picture of a file or of a sheet of glyphs byte after byte (`premultiply`,
`picture`), once for each. To be made faster before 6.0.0.

## What lies over the picture of a game

`flat_draw.fdg` behind `engine/render/FlatDraw.h` draws bars, labels, lines, pictures and panels of text over a finished frame, instead of the lists of
Dear ImGui (owner, 2026-12-29: ImGui leaves the engine before 6.0.0). It has the letters of `ui_font.fdg`. In use: overlays of a game and of a grid, the
race, controls for fingers, the loading screen, the pointer of a gamepad, the voxel example, `apps/place`. Pictures of random scenes, made by one small
rasterizer from the lists of both, differ by 0.0003 of full brightness on average, at the soft edges only; every text has the size it had.
A frame of 30 bars with frames, dots and labels takes 112 microseconds instead of 17: 150 calls, each through the border. To be made faster before 6.0.0.

`flat_window.fdg` behind `engine/render/FlatWindow.h` has the windows of tools, benches and examples: buttons, check boxes, sliders, numbers that are
dragged, headers, trees, lists, fields with text, pictures, scrolling, hints; a call for each item in each frame, as before. In use: `apps/renderbench`,
the examples of physics and cloth, `demos/anatomy-fps-spas`, `apps/actor`, `apps/modelview`, `tools/vivid-creator`,
MARKUP in the game. The same clicks, wheel and keys give the same numbers and
texts as in Dear ImGui, sizes and places are the same within two points. Differences: a list opens below its field inside the window, not over it;
windows lie in the order in which they are asked for, a press does not raise one; arrows are filled triangles; every title is blue. Three windows
with 40 items take 59 microseconds instead of 14; the process keeps one size over 30,000 frames.
MARKUP was drawn by its old and its new code with the same marks, notes, clicks and typing on a screen, a phone and a phone on its side: every part is
in the same place within three points. "..." opens a panel above its button and the evidence of a frame is a panel under its chip; both were popups.
Dear ImGui is no longer in the repository: a new tool takes `FlatWindow`, a screen of a game takes RmlUi.

## The documents of the interface

RmlUi stays (owner, 2026-12-29). `ui_tree.fdg` asks it for elements, attributes and places through one door; what works on documents is written over it.
The screen reader and the look for texts that do not fit: 3,000 random screens with 60 steps each, 47,000 texts said and 229,000 found, are the same as
before but for one thing: a long text in a report ends between two letters, not within one. A frame of the reader takes 1.1 of the time; its memory
does not grow over 60,000 frames.

What a person does (`ui_layer.fdg`): the pointer, keys, a finger through InputFlow, fields, the keyboard on the screen. `UiLayer.cpp` keeps what belongs to
RmlUi and the window: interfaces, contexts, drawing, the model of `keyboard.rml`. 3,100 random screens, 150 steps each (fingers, a mouse, keys, letters,
languages, documents that open, change and close, spoiled `keyboard.json`): the same events, answers, places of lists, values of fields and keys. One
difference: a touch with the number -1 is nobody's, before it could end nothing and count as taken. The time is the same (0.95), memory stays at 8.5 MB
over 200,000 steps. The comparison showed a crash of RmlUi, before the port too: an element pressed by a finger and a mouse at once that goes away
before the release. It is mended in `third_party/rmlui/Source/Core/Context.cpp`.

## Ready, waits for its callers

The host of a client starts the loading screen and shows the skeletons, so these C++ files go when `apps/client` moves. Compared through a
device that notes every call: 11,500 random blocks of a project with whole starts, 16,600 random plays of the skeletons of `tests/data/spine` with
spoiled files among them; no difference. A skeleton takes 0.66 of the time.

Controls on the screen and the lines over a race: 9,500 random players with 200 steps of fingers, buttons and settings and 60 races each, 64 million numbers
of what they do and draw: all equal in every bit. The report of texts that do not fit has a test of its own.

Effects of particles (`effects.fdg`, over the same `fx_show.fdg` as the C++): 1.8 million random steps of all operations with the effects of `demos` and
`examples`, broken files, effects that start others, a device that fails: the same handles, particles, lights, looks, texts of errors and calls of the device, 0.87
of the time, memory flat over 8,000 frames. Two things differ: `init` that works clears the error of one before, and a graph of a shader that does not compile
is told in `errors` only, not on stderr as well. 6,000 random files with programs, graphs, volumes and comments: equal, there and back.

- `engine/fx/FxEffect.cpp`: `fx_files.fdg`
- `engine/fx/fledge/EffectFile.h`: `fx_files.fdg`
- `engine/fx/fledge/EffectFile.cpp`: `fx_files.fdg`
- `engine/fx/ParticleSystem.h`: `effects.fdg`
- `engine/fx/fledge/ParticleSystem.cpp`: `effects.fdg`
- `engine/view/Frustum.h`: `plane_tests.fdg`
- `engine/ui/TouchControls.h`: `touch_controls.fdg`
- `engine/ui/RaceHud.h`: `race_hud.fdg`
- `engine/ui/UiLanguage.h`: `ui_language.fdg`
- `engine/splash/SplashData.h`: `splash_file.fdg`, `splash_play.fdg`, `splash_screen.fdg`
- `engine/splash/SplashData.cpp`: `splash_file.fdg`, `splash_play.fdg`, `splash_screen.fdg`
- `engine/splash/SplashScreen.h`: `splash_screen.fdg`
- `engine/splash/SplashScreen.cpp`: `splash_screen.fdg`
- `engine/splash/SplashBoot.h`: `splash_boot.fdg`
- `engine/splash/SplashBoot.cpp`: `splash_boot.fdg`
- `engine/spine/SpineSkeleton.h`: `spine_figure.fdg`
- `engine/spine/SpineSkeleton.cpp`: `spine_figure.fdg`
- `engine/spine/SpineRender.h`: `spine_figure.fdg`
- `engine/spine/SpineRender.cpp`: `spine_figure.fdg`
