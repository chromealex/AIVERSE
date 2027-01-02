# Built-in factory checks for generic headless kits

Base c750d8dcb3, implementation 80fef6700e, pin 7e23e18aa9. Shared progress 31.3% switched, 58.4% written. Integration owner records the stage in docs/fledge/apps.md and docs/features/fledge-apps.json.

## Scope

The same native directory was eligible when inferred from the content path and ineligible when supplied as NEMI_NATIVE_DIR. apps/headless/fledge/Default.cmake now recognizes twelve checked-in directory pairs. The ordinary AUTO checkout and generic kits use the same sample test. The standard registration in engine/fledge/game/project_modules.fdg is already present in generic builds.

Compared each version 1 CMake registration, C++ factory symbol, rules.json module ID, local include and corresponding Fledge registration. Every native directory currently contains exactly CMakeLists.txt and one translation unit. The quoted includes reference only GameCore.h, GameQueries.h and NativeSystem.h in the shared engine. No sample-specific header, generated installer or linked project library is needed.

| Project group | Module IDs | Fledge owner |
| --- | --- | --- |
| demos | encounter, fogtour, courtyard, selection_range | project_modules dispatch |
| examples/genres/rts | action_rpg_rules, moba_rules, survivors_rules, tower_defense_rules | wave_rules |
| examples/genres/rts | city_builder_rules, colony_rules, idle_rules, survival_rules | resource_goal |

Earlier executable evidence is in [demo factories](fledge-apps-demo-factories.md) and [RTS selection](fledge-apps-headless-genres-auto.md). The new check covers the local native tree. The existing kit verifier still checks engine and runtime inputs. Rules and maps remain runtime data.

## Updating a factory

Any extra local file, changed source, registration, symlink or additional installer disqualifies this sample. AUTO emits a warning when a known sample has changed. A guard also checks the directory during incremental builds, including replacements preserving timestamps. Compiler AUTO gates nemi_headless and kit AUTO gates nemi_headless_kit_check. A changed guard input fails the target. An explicit OFF, custom factory directory, protected content and hot reload retain their previous policies.

Before refreshing a sample pin compare the updated implementation against its Fledge owner. Each SHA-256 covers the sorted concatenation of filename, colon, lower-case SHA-256 of LF text and newline for each of the two files. Uniform LF and CRLF inputs are supported. An added private dependency needs a fresh review of the inventory. Income retains its separate LivePatch identity and shares input checks and build guard wiring.

## Checks

- cmake -P tests/tools/fledge_headless_default.cmake and cmake -DCHECK_INCOME_FACTORY_ONLY=ON -P tests/tools/fledge_headless_auto.cmake passed.
- python3 -B tests/tools/fledge_headless_kit.py -v passed 11/11 in 158.943 seconds. The new tests/tools/fledge_factory_kits.py uses the existing small compiler fixture, actual sample source trees and one CMake cache. Explicit and distribution x86_64 float kits each selected all twelve projects. Fog and tower defense exercise implicit selection, mismatched directories, added headers and installers, LF and CRLF, changed files, symlinks, preserved timestamps and embedded NUL. The last case configures compiler AUTO and builds only the factory check.
- No production runner rebuild, kit generation from the full engine or new runtime comparison. During integration exercise tests/tools/fledge_headless_demos.py and tests/tools/fledge_headless_modules.py on the production kit.
