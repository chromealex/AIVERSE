# PRISMA in Fledge: pictures, the graph of a frame, the compositor

The numbers of the passes, FBX, rays and draws by the card are in [render.md](render.md). This page goes on from there.

| Module | What it does |
| --- | --- |
| `post_store` | the pictures that PRISMA draws into, by the size of the scene: three sizes at once, what waits for the card, how many bytes |
| `frame_plan`, `frame_graph` | the order of passes and shared memory; what a device can not do; the pool; drawing a plan |
| `post_draw` | one pass over its target; the steps of `post_chain`, straight or through a graph |
| `post_scene` | shaded corners, reflections of what is on the screen, movement, the open shutter, focus |
| `post_eye` | how the eye of a view gets used to the light |
| `post_finish` | the picture that is shown, SMAA or FXAA, FSR 1, into the pass of the caller |
| `post_lens` | the lens of close views: the distance that it follows, the blur behind, fewer samples under load |
| `post_traced` | reflections with rays: how much the card can do in time, whether they run and why not, the rays, their noise, the last mix, what the rays did |
| `post_together` | frames brought together: the two pictures of a view, how surfaces of MACRO find their place one by one, which of them look for their point with rays and how many places may ask, the picture of receivers |
| `post_picture` | the end of a frame: glow, flares and shafts beside the picture, a scene that was drawn larger, which program the last pass gets and what stands in for one that a device does not take, the places of its pictures |
| `post_programs` | what is made once: the programs of the passes, the text of the last pass with a graph of the author in it, tables of SMAA and of colours, pictures of files |
| `post_report` | what became of each effect of the author, and why it was not drawn |
| `post_compositor` | the `compositor` of a profile: reading it, its order, drawing it |

`exports/passes.fdg` is for this area only, so other threads do not write into the same file.

**The store is an array of whole numbers** that C++ owns (`PrismaStore.h`): a head of 4 and rows of 9. A call gets it with room for 160 rows more. A
size is a number, 0 for none; `PrismaStore::Size` took the place of `Prisma::Sized&`, and a `PrismaTarget` is a copy, not a reference into a map.
What waits is a row too, with the number of the card's work, or without one where a device has none: then it goes when all is idle.

`PrismaStore::uses()` counts how often a size was asked for. The noise of ambient occlusion and reflections turns with it.

`Prisma::runCompositor` and `runSteps` give programs and pictures through calls, because `Prisma.cpp` still makes them.

`PrismaDrawing` of `PrismaPasses.h` is the C++ side of `post_scene`, `post_eye`, `post_lens` and `post_traced`; `prismaTold` of `post_report`; `PrismaTogether.cpp`
of `post_together`; `PrismaPicture.cpp` of `post_picture`, which runs `post_chain` and `post_finish`; `PrismaPrograms.cpp` of
`post_programs`.

Gone: `PrismaRenderGraph.h`, `PrismaGraphDispatch.h`, `PrismaGraphResourcePool.h`, `PrismaRhiExecutor.h`, `PrismaBloomGraph.h`. `PrismaGpuRetirement.h`
stays for `Renderer3DMotion.h` and `PrismaScreenLighting.h` until these move.

`tests/fledge/prisma_calls.cpp` draws frames of any effects, sizes, views and qualities on a device that writes down every call and sometimes refuses
one. The recorded sums are those of the C++ before. Its third group of scenes has receivers of reliefs in several frames (`relief_receivers.h`, shared with
`relief_history.cpp`).

## The renderer of scenes in Fledge

`Renderer3D` moves as Fledge that Fledge calls; nothing in C++ calls it yet. The old C++ stays until the whole renderer can switch.

| Module | What it does | Instead of |
| --- | --- | --- |
| `drawn_model` | models and draws as the renderer uses them, which materials can go into a batch, rules of materials, rows of baked clips | the parts of `Model.h`, `ModelDraw.h`, `ModelMerge.h` that a frame reads |
| `model_queue` | the parts of a draw: seen or not, the level of detail, material, pose, light, grains, whether the card can choose the level | the rest of `Renderer3DModelQueue.cpp`, `ModelLodTransition.h`, `ModelHostRigidLod.h` |
| `model_kept` | what is kept from picture to picture of draws that never move: places of nodes, and their parts | `Renderer3DStaticModels.*`, `StaticModelCachePolicy.h`, `ModelStaticEligibility.h` |
| `model_moves` | the wind of the scene for a draw, streams of vertices that a kernel wrote, what an owner promises to the pages of the sun's shadow | `applyWindRig`, `Renderer3DModelShadowChecks.h`, the checks of `ModelVertexStreamOverride.h` |
| `model_submit` | what a game calls for each model: all who collect draws, then the queue | `drawModel`, the start of `drawModelImpl` |
| `look_rows` | the numbers of a material for the shader, light inside it, which picture stands in which slot | `MaterialSubsurface.h`, the rows of `Renderer3DModelDetails.h`, the finding of pictures in `Model.h` |
| `item_rows` | the numbers of each thing, the commands that draw many at once, the colours of levels and calls for the editor | `packModelInstance`, `packModelIndirectCommands`, `LodDebugPalette.h` |
| `texture_slots` | which slot of the card each picture gets, and what is left out when they do not suffice | `ModelSamplingPolicy.h` |
| `model_choice` | which program draws a thing, or why it cannot be drawn so: fine surfaces, plates, pages of shadows, light from around, graphs, tiles | the rules of `ModelPipelineCache::get`, `slabCandidate`, `modelSlot` |
| `model_texts` | the text of that program: names for the shader, graphs, moved slots, the graph of a surface that rays meet | `ModelProgram.h`, `ModelGraphText.h`, `ShaderText.h`, `MacroSurfaceRayText.h`, most of `ModelDrawText.h` |
| `model_programs` | shaders and pipelines made for a choice, beside the frame if the card can, before the first frame (`warm`), and their end | the rest of `Renderer3DPipelines.cpp` |
| `choice_trial` | random things and passes for these three | |
| `model_batches` | draws things that share a program by one call, or makes the card ready for commands that draw them: programs with rays and pages of shadows, all that the shader reads, counts | `drawModelBatch` of `Renderer3DModelBatches.cpp` |
| `model_commands` | many parts by one call of the card, rows of commands that are kept from picture to picture | `drawModelIndirectBatch`, the layouts of `Renderer3DCpuBatches.*` |
| `model_costs` | which of these ways are wanted, and what they cost for each shared buffer | the policies of `Renderer3DCpuBatches.*` |
| `look_match` | whether two materials are the same to the card, and a number for each | `equivalentGpuMaterial` and its kin in `GpuMaterialState.cpp` |
| `batch_trial` | random scenes, passes and calls for these four | |
| `card_draws` | lets the card choose what is seen and which level: records of all parts, lists of commands, pages of shared buffers, the second pass of hidden things | most of `Renderer3DModelGpu.cpp`, `Renderer3DGpuDraws.h` |
| `card_clusters` | clusters of STRATA that the card has chosen in place of a thing: only for the picture and the thing they were chosen for; choices for lamps and mirrors; one thing with commands that Metal wrote | the STRATA parts of `Renderer3DModelGpu.cpp`, `Renderer3DStrataProbe.h`, `StrataMetalIcbRoster.h` |
| `cluster_trial` | random things with such clusters | |
| `card_materials` | which materials a list of the card can hold, and their numbers | `GpuMaterialResourceTable.h` |
| `card_runs` | commands of a list put together into runs, commands that Metal writes for itself | `GpuLodRuns.h`, `GpuIcbPolicy.h`, the end of `Renderer3DModelGpu.cpp` |
| `card_trial` | random scenes, changes and passes for these three | |
| `model_trial` | random models, draws and pictures for the tests of these modules | |

What a tool wants to know about the queue (the entity behind a part, the time it took, models that a test follows by name) comes with the frame that owns it.

A scene of `model_trial` was given to both: the C++ read it as numbers. 5998 scenes with 150,000 parts are the same in every bit, with GCC and Clang and
with the card's fading on and off. The sums in the module are those of the C++. Speed: not measured yet.

`model_kept` keeps parts for each node, not for the whole draw: a node whose level of detail changes is worked out alone. An owner that counts the changes of
its materials spares the comparison; there is no table of owners apart. 5996 scenes drawn twice are the same as in C++, with places, with parts and with both,
but for two things that are meant to differ: a kept part gets the number of the call of today (the C++ left the old one), and a model whose given box says
that its vertices move is tested as without keeping (the C++ then tested it with another box). A test in `model_trial` draws 798 scenes from eight
places each, changes something in between, and needs the same queue with and without keeping.

With a wind, streams, promises (most hold, some are broken in one place) and the editor's views of a rig: 6000 scenes are the same with both compilers.

The rows of 19999 random materials, their layouts of slots, and the rows and commands of all things of 5998 scenes are the same too.

### Programs of models: what differs from the C++

- The C++ knew a program by a row of bits in which some had two meanings. A thing that fades and keeps its depth could get the program of a clip that is
  kept (its joints then came from the wrong place), and materials with one side and with two shared the mask of what is selected: who came first decided.
  Here all that the text and the pipeline depend on is in the row (`shader_row`), which a test checks.
- The passes that draw depth first or again share the shader of the usual pass. The C++ compiled the same text twice.
- The mesh stage of Metal is still text in `ModelDrawText.h` (`kMesh`); `model_texts.Sources` takes it as `mesh`.

### Batches of models: what differs from the C++

- A program is found by all that its text depends on, see above: with a graph that moves corners the C++ could give a plain draw the text that was made
  for a thing that fades, whichever came first. 1 of 16000 scenes shows it. A clear thing likewise got the writing of depth of the one before it.
- An error of a program is told once; the C++ made some programs twice and told it again.
- A shared buffer is known by a number that is never used again (`Model.page`), not by its address.
- The caller proves how many indices lists of clusters and of the card hold (`Call.indices`); the C++ asked other parts of the renderer.
- Pages of the sun made from the very triangles of STRATA (`Others.resident`) are there, but the C++ had them switched off when it was compared.

The programs that compare with the old C++, and how to run them: `tests/fledge/compare/passes/README.md`.

### How the batches were compared

16000 random scenes of `batch_trial`, each with 12 calls (10000 with Clang, 6000 with GCC). Both sides drew on the same device, which writes down every call with all that is bound,
refuses programs and draws, and is lost sometimes. The same are: the calls, what is bound at the end of each, what other parts are asked, the commands,
the answers, all counts. 100000 pairs of materials that differ in one field are the same or not as in C++, and so are their numbers.
The kept bytes of rows are counted another way and were left out. The adaptive costs of `model_costs` have only tests of their own yet.

### Draws that the card decides: what differs from the C++

- One kernel makes the runs; the C++ had one for each place that asks.
- What belongs together is found by numbers (`shape_number`, `Model.page`), not by addresses, so the order of lists is the same in each run of a game.
- Rows of a page that nobody wrote are zero; the C++ left what stood there before.
- The least number of commands for a list may be told from outside only as a whole number.
- A choice (`drawn_model.Chosen`) says itself what it is for, and names its chooser by a number of the scene (`card_clusters.Views.choosers`).
- Choices for lamps and mirrors come back as a list (`choose_aside`), they are not written into the things.
- What else goes on in a frame that is checked is one answer of whoever owns it (`Checks.quiet`); the C++ asked eleven parts of the renderer.
- Asking twice with the same maker of commands is not refused at once: the second thing gets no commands and is drawn as usual.

### How the draws that the card decides were compared

152000 random scenes (106000 with Clang, 46000 with GCC) of `card_trial`, each with a few frames, changes between them and a second pass. Both sides ran on the device of `tests/fledge/recorder.h`,
which writes down every call and what is bound, refuses some and is lost sometimes. The same are: the calls, the records, the lists and their pages, the runs,
what is drawn for each, whether a list is kept or made anew. How often lists were found again by their hash was not compared.

Clusters: 122000 random cases of `cluster_trial` (82000 with Clang, 40000 with GCC), 0 differ: whether each thing may be drawn so (main picture, sun, lamp, mirror,
with one or two things wrong in most), the choices for lamps and mirrors with every call, which thing a check is for and whether it still fits.
Not compared: a yes for clusters with one mask for many instances, and writing and drawing the commands of Metal, which `card_clusters_test.fdg` does
with `strata_chooser` and `strata_icb` from their beginning.

## Ready, waits for its callers

- `engine/render/Renderer3DModelQueue.cpp`: `model_queue.fdg`
- `engine/render/Renderer3DStaticModels.cpp`: `model_kept.fdg`
- `engine/render/Renderer3DStaticModels.h`: `model_kept.fdg`
- `engine/render/StaticModelCachePolicy.h`: `model_kept.fdg`
- `engine/render/ModelStaticEligibility.h`: `model_kept.fdg`
- `engine/render/Renderer3DModelShadowChecks.h`: `model_moves.fdg`
- `engine/render/ModelHostRigidLod.h`: `model_queue.fdg`
- `engine/render/ModelLodTransition.h`: `model_queue.fdg`
- `engine/render/ModelSamplingPolicy.h`: `texture_slots.fdg`
- `engine/render/MaterialSubsurface.h`: `look_rows.fdg`
- `engine/render/LodDebugPalette.h`: `item_rows.fdg`
- `engine/render/Renderer3DPipelines.cpp`: `model_programs.fdg`
- `engine/render/Renderer3DPipelines.h`: `model_programs.fdg`
- `engine/render/Renderer3DModelBatches.cpp`: `model_batches.fdg`
- `engine/render/Renderer3DModelGpu.cpp`: `card_draws.fdg`
- `engine/render/Renderer3DGpuDraws.h`: `card_draws.fdg`
- `engine/render/Renderer3DStrataProbe.h`: `card_clusters.fdg`
- `engine/render/Renderer3DModelStrata.h`: `card_clusters.fdg`
- `engine/render/StrataMetalIcbRoster.h`: `card_clusters.fdg`
- `engine/render/GpuLodRuns.h`: `card_runs.fdg`
- `engine/render/GpuIcbPolicy.h`: `card_runs.fdg`
- `engine/render/GpuMaterialResourceTable.h`: `card_materials.fdg`
- `engine/render/ModelProgram.h`: `model_texts.fdg`
- `engine/render/ModelGraphText.h`: `model_texts.fdg`
- `engine/render/ShaderText.h`: `model_texts.fdg`
- `engine/render/MacroSurfaceRayText.h`: `model_texts.fdg`

## Speeds

Whole frames on a device that does nothing, 1280 x 720, Clang, microseconds before and now: only the last pass 4.8 / **5.9**, glow of nine passes
5.9 / **9.4**, the same through the graph and its pool 6.8 / **14.5**, a compositor of four passes 5.1 / **7.5**, SMAA and FSR 5.2 / **7.1**, corners,
light and focus (13 passes) 8.8 / **14.6**. Slower by about 0.4 us for each pass: a call into Fledge for each, targets found by going through the
rows, and the graph is planned anew each frame (the C++ kept the plan).

1000 scenes of `prisma_calls` (Fledge at -O1, all of PRISMA counted): receivers of MACRO 0.27 / **0.37** s, ends of a frame 0.25 / **0.32** s. The numbers of
all effects are copied for each of the two calls, 64 for an effect.

`GPU-TWIN: exempt`: this tells the card what to draw. `SIMD: exempt`: a few numbers for each pass.
