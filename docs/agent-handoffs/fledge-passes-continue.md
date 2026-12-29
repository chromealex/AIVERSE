# The renderer of scenes, PRISMA and FBX in Fledge: where to go on

For whoever takes the area over, 2026-12-29. All that is done lies in the shared branch `claude/project-thread-85kgdi`; nothing half done is left on
`claude/project-thread-uonxyl`, which is the same work. Fledge daf7494932. Moved 31.4 % of the engine, written 54.2 % (`tools/fledge/progress.py`).

## Rules of the owner

- No new C++ or Lua. Everything of the old engine is moved, also what only tests use: "Ничего не удалять".
- No bridges that will go again: Fledge calls Fledge. A module whose C++ callers move soon lands unconnected, compared by its own test; the old C++ stays until the
  callers are moved. Such a file stands in `docs/fledge/passes.md` under `## Ready, waits for its callers`, in exactly that form (`progress.py` reads it).
- Look into `packages/` and `std/` of chromealex/fledge first; keep no copies of algorithms.
- Each stage has a handoff here, pushed with it. Speed is tuned at the end, but 6.0.0 may not be slower than the old C++: slow places with numbers go to
  "Speeds" in `docs/fledge/passes.md`.

## Done

FBX; of PRISMA the effects, passes, eye, lens, compositor, targets, graph, report, traced reflections, history, end of a frame, programs and files; maps of the
sun, rays, order of draws, choices of the card (all connected). Unconnected, for a renderer in Fledge: queue, kept and moving models, rows of numbers, texture
slots, programs, batches, commands of the processor, draws of the card, clusters (STRATA). What each does, how it differs from the C++ and what was compared:
`docs/fledge/passes.md` and `fledge-passes-*.md` beside this file. Tests: `python3 tools/fledge/module_tests.py card_draws card_clusters strata_choice`,
`fledge test --in X.fdg X.fdg` in `engine/fledge` for model_queue, model_trial, choice_trial, batch_trial, card_draws, card_materials, card_runs.

## Left, in this order

1. `Renderer3DModelPass.cpp` (1412 lines): read, not begun. See below.
2. `Renderer3DModelReplay.cpp` (1186): draws of the main picture again for parts of it, receivers of fine surfaces. `icbMaterialEligible` of it is done:
   `card_draws.may_draw_fine`. The plain part of the list is `selected_draws.fdg`.
3. `Renderer3DModels.cpp` (145), `Renderer3DModelDetails.h` (122), `Renderer3DModelLod.h` (49): look first what of them the modules above have already.
4. `Renderer3DMainOpaque.cpp` (578): `drawMainMeshItem` can stand on `mesh_draw.fdg` (`bind`, `bind_shape`). `Renderer3DOpaqueReplay.cpp` (444).
5. `Renderer3DSubmission.cpp` (322), `Renderer3DSubmissionLog.*` (272).
6. PRISMA: `Prisma.cpp` (2296, mostly the state of views): sizes for an output, statistics of memory and of what is retired, shock waves, which upscaler is active;
   `PrismaLiveTuning.h` (475), `PrismaScreenLighting.*` (337), `PrismaDlssNgx.cpp` (228, a library of its vendor). Old functions of `PrismaFrame.*` that only tests use.
7. The list of slow places with measurements.

Not in this area: motion, reactive, rays, trace, probes, mirror, reflections, shadows of `Renderer3D`; water, surfaces and transparent things.

## ModelPass: what is known

`renderModels(phase)` has five parts:

- **Selection** (old lines 88 to 215): which things a pass takes. All that it reads is in `model_queue.ItemNumbers`, except the policy of clusters (`GeometryPolicy`:
  `occlusion` is `asks_hidden`; `clusters`, `occluder`, `shadowClusters` and the two errors are not in `drawn_model.Draw` nor in `Item` yet) and `GeometryData`
  (clusters and source triangles of each part; `drawn_model.Model` has only `in_clusters`). `n.part_index` is the old `geometryPrimitive`. Two tests of a box differ:
  `modelBoxVisible` is plain comparison, `geometryBoxVisible` is `screen_box.outside`. `screen_box` has `pixels`, `cover` and `hidden` of the 64 by 36 depth buffer.
- **Groups of looks** (215 to 385): equal looks get one number for the whole scene. `look_match.number` finds candidates, `look_match.same` decides; `palette: true` for the
  experiment with own colours. The order is `draw_order.fdg`: `find_groups`, `set_modes`, `arrange`; costs of a page are `model_costs.permit`. For `DrawKey.shape` use
  `card_runs.shape_number`, else pages of `card_runs` do not fit the order.
- **Kept receivers** (585 to 675): only gathers batches and gives them to `renderReceiverMrt` of ModelReplay. Take it as a function that ModelReplay fills in later.
- **Lists of the card** (710 to 900): for each `card_draws.Encoded`, look whether `card_draws.bound` is still what `card_materials.holds` its ticket for, bind with
  `model_batches.batch` (`submit: false, card: true`, for rays `list: List.Card` and `indices`), run it, then mark `covered`. If a list with rays fails while
  the card is healthy, the same once more without rays.
- **The rest one by one** (900 to 1215), for each place in the order: covered things; `card_clusters.submit` of a check; clusters by `card_clusters.may_draw` and an
  indirect draw with `room` commands; pages and rows of `card_runs` (`draw_page`, `draw_row`, `submit`); 32 packed things of `draw_hiding`; one command of the card;
  `model_commands.draw_list` for enough different shapes, with `model_costs.learn`; else `model_batches.batch` for as many as look alike, for one thing with
  clusters by `mesh_clusters.choose` (`drawGeometryBatch`). `batch_choice.allow`, `refuse` and `took` learn whether a command pays.

Then `prepareOcclusion` (`screen_box.cover`, at most 8192 triangles of a scene). Lines that only print for `NEMI_*_TRACE` and `..._PROFILE` have to be kept too.

A comparison can grow out of `tests/fledge/compare/passes/card`: there the old `prepare` of the card's draws already runs beside the Fledge one on the same scenes; `rankOf` in
`make.py` shows how to replace the order by address, which changes from run to run, by the order of numbers.

## Comparing with the old code

`tests/fledge/compare/passes/README.md`. Six comparisons for the renderer of scenes ran from an empty folder on 2026-12-29 with Clang, 400 cases each, none
wrong; before that hundreds of thousands with Clang and GCC (numbers in the handoffs of the stages). The older programs there for PRISMA, FBX and finished parts were
not run again after their paths were changed.

## Landing

Merge the shared branch, `fledge fetch --locked` in `engine/fledge`, run the tests of the part, then `FLEDGE=<compiler> bash tools/fledge/land.sh`. Never force-push. Generated files
are only made by whoever builds the whole. New modules that no C++ calls go into `engine/fledge/not_called.fdg`. A change of `Call.h`, `real.fdg`, the package lock or the
compiler touches everybody.

## Traps

- Two modules that are used together may not have a public function of the same name. Exported libraries keep no globals. Names of types in exports are unique over all exports.
- Slices of arrays are copies; value structs are copies; `==` does not compare vectors and arrays. No tuples, no `step` in `for`, no struct update, no default fields.
- `max` and `min` take one or two arguments; f32 and f64 do not mix; `0` beside a u64 in a ternary needs `u64(0)`; an element of a module-level `[f32]` needs `f32(...)` in `vec3(...)`.
- `[a, b, c]` of plain numbers may be read as a vector: declare the type. `if let c = <vec4?>` gives a value without `.xyz`.
- Only int, f64, bool, str and plain enums go into `$"..."`. Keys of maps: whole numbers, str, plain enums.
- Never two `random()` calls in one list of arguments or in operands of `+` in C++ tests: GCC and Clang differ. Eight `tests/fledge/model_*.cpp` do it, so their sums hold with GCC.
- A small library of Fledge built by hand has its own runtime: `nemi_fdg_memory_*` of another one does nothing for it.
- `pretended_gpu` (tests of modules): a null list crashes it; draws are summed by contents, not by address. A change of it changes recorded sums of all module tests.
- `model_trial.fdg` and the other trials grow only at their ends, else all recorded sums change.
- `vulkan_two_pass_hiz` and `vulkan_lod_fade` run without a card on lavapipe (`VK_ICD_FILENAMES`).

## Not run

The whole engine with these modules, MSVC, macOS (commands of Metal only on a pretended card), the web, phones, speed of the unconnected modules.
