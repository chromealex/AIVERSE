# Authored AI assets on the match path

Base 457746a3cc, plan d0b1bb6ed7, code a57d1a1192. The shared progress reading at the base was 31.4% switched and 58.7% written. `progress.py --left` counted 377 source lines in `libraries/include/nemilib/BehaviorData.h`.

## Ownership

`game/ai_authored.fdg` implements the header's public readers, writers and settings checks. `planning_at` accepts a subobject of the existing match rules document. `rule_minds.fdg` still owns JSON schema and row validation. The match planner, shared attention budget, personality, memory, capture, learned model, director and query validators each own their original invariants. The new API sorts copies when writing authored arrays and preserves full unsigned mask and sample IDs as decimal strings.

`game/authored_plans.fdg` shares one graph decoder. It keeps the caller's dense vocabulary check for Gather and Waypoint and accepts sparse action IDs for general definitions. Already ordered rows go directly into planner storage. Only shuffled rows allocate an index permutation. No per-tick changes.

`BehaviorData.h` is listed as Ready. Native includes still remain, including `BehaviorAuthoredEcs.h`, `BehaviorModelBinding.h` and the private JSON helpers used by `BehaviorLlmHost.h`. Keep the header until those consumers move. No new C++ bridge or generated files.

## Verification on macOS arm64

- Fledge 7e23e18aa9, fixed and float. `tests/fledge/modules/` JIT results in each mode were `ai_authored` 5/5, `authored_plans` 1/1, `example_intents` 3/3, `gather_module` 5/5, `waypoint_module` 7/7 and `director_module` 4/4. The first staging directory lacked the relative examples path for two example intents. Repeated with the project layout and the actual Transmute and Workshop inputs. The final document subobject entry was retested with the five new tests.
- `python3 -B tests/tools/fledge_ai_authored.py "$REFERENCE_BUILD" --release` against existing fixed and float CMake builds. The probe compiles the original header and links the original engine libraries. The C++ implementation already calls Fledge via RuleRows and plan validation. This compares the authored adapters and their inputs. Both implementations use the same underlying planning algorithms. Real Waypoint, Gather and Director assets and generated GOAP, HTN, tree, capture, profile, query, model and training cases gave 34/34 matching canonical documents, field rows or exact diagnostics per mode.
- Median ns per Waypoint planning read, five processes of 200 reads each. Excludes builds and startup. C++ then Fledge Release. Fixed text 20137 → 19382, parsed document 13069 → 12160. Float text 20408 → 19005, parsed document 13245 → 12302. Earlier single-run fixed text timing before the action allocation change was 19901 → 22472. Another run under concurrent builds reached 31561 for Fledge. Use repeated isolated measurements for performance decisions.

Next, pass existing document locations into `planning_at` for additional match installers. Preserve each project's own action vocabulary and budget restrictions. No whole-project build or full module matrix was run here.
