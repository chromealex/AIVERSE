# Paused match transactions for objects and logic

Base `bd7a3aecb6`, plan `e363a78fb1`, implementation `650c977ba8`. Last shared progress measurement was 31.4% switched and 58.9% written before these two Ready entries.

## Owners and scope

- `engine/fledge/game/live_patch.fdg` adapts both `engine/livepatch/ObjectPatch.h` and `LogicPatch.h` to `live_session.Owner`. A prepared change holds the original match, tick and host callbacks. Publication rechecks permission, saves a moment, edits via the match's own command path, checksums the result and reports the change. Undo additionally requires the post-edit command count and checksum. A failed operation restores the entire batch. The C++ Studio callers remain.
- The typed parser in `object_patch.fdg` also feeds the existing packed ABI. The read models cover addresses, editable fields, component slots or hex and logic owners. `game/archive.fdg` records primitive widths only when requested by `game/persistent_ecs.fdg`. A raw block produces an opaque value. Whole-module codecs without per-entity access retain their existing module-only write policy.
- `game/match_setup.fdg` registers the rules owner before project owners, following GameCore and LiveEdits. It folds changes over the original rules using `rules_tuning` and installs them through `live_edits.tune`. Titles in `game/match_run.fdg` are outside hashes and saves. No dynamic loading, UI, network permission or new command format.

## Verification

The native reference is `tests/fledge/compare/old_sums/live_patch.cpp` linked in place of the test main with the libraries and flags of `nemi_livepatch_object_tests`. The available arm64 reference lacked two required symbols, so the actual comparison used the matching x86_64 build. Existing C++ object, logic and component tests passed. The fixed GameCore and Fledge runs agreed on the following unsigned checksums for the scout at `entity:1:0`.

| State | Checksum | Commands |
| --- | ---: | ---: |
| Initial and after each rollback | 11268572417832817976 | 0 |
| Unit.hp 12.5 | 13720163088939612668 | 1 |
| Rules scout move.speed 5 | 15645880411796212097 | 1 |

`tests/fledge/modules/live_patch_test.fdg` passed 6/6 in each mode via `fledge test --interpret --in` in the staged package. Only fixed asserts the native sums. Cases include partial refusal, stale undo, authority changes, local code denial, logic save/load, opaque data, primitive widths and default component values. Existing object_patch tests passed 3/3 in fixed.

For 20 prepare/publish/rollback cycles, medians of five batches after warmup were 3.385 ms object and 8.771 ms rules on the x86_64 C++ test build, and 1.176 ms object and 3.261 ms rules using arm64 Fledge run. These are different toolchains and architectures, so this is not a Release speed comparison. For 200 ordinary writers with 1,024 half-width writes each, five-run Fledge medians were 3.792 ms before and 3.640 ms after enabling optional tracing. Ordinary saves allocate no width array.

Next, regenerate shared adapters in the integration build and switch Studio's host bindings when those callers move. No shared library generation or full build in this stage.
