# Module permissions and scenario names

Base `5862d2526b`, implementation `69c09a8f74`. Last shared progress reading was 31.3% switched and 58.3% written. Plan and changed paths are in `docs/fledge/sim.md` and `docs/features/fledge-sim.json`.

## Native comparison

- `engine/sim/SystemRegistration.h` checks the concrete module first, then its one explicit service. [Module services](fledge-sim-module-services.md) covers typed projection and a failed required lookup. The live adapter in `game/field_permissions.fdg` installs exactly one service on the bound top-level installer. Nested systems cannot grant access. Fledge uses bound callbacks in place of C++ base-class casts. An installer passes its own policy and command code to install and calls apply from its command handler.
- `apps/editor/PhysisLiveEdit.h` queries that service for permission. Local submission requires an editable runtime, command authority, no command sink, host permission and a nonzero 16-bit command type. The session tracks the intended field set by ID, kind and exact archive fingerprint. A successful submit only confirms scheduling. A competing write to the same revision, missing handler and rollback are distinguishable. Use replace_source when switching simulations. UI expectations and permission callbacks stay outside the archive.
- `engine/physis/PhysisFieldRuntime.h` provides the trusted command and editable field registry. [Field changes](fledge-sim-field-changes.md) covers packet words, archive bytes and the server ingress helper. The local adapter uses the existing command queue, PHYSIS tick and persistent ECS resources. Replaying a trusted command checks its metadata and revision independently of local editor permissions. Ordinary matches do not install this adapter.
- `engine/sim/ScenarioTimeline.cpp` uses the outer module name when creating and validating a replay. `game/timeline.fdg` previously hardcoded game for both. The new match_run.module_name reads the installer callback. The default matches `GameCore.h` for the grid and nested hosts. The direct HeroDuel registration returns heroduel as in `apps/battle/HeroDuel.h`.

## Ready assessment

`SystemRegistration.h` is ready on the Fledge side. Setup runs directly through the installer for one match. [Module callbacks](fledge-sim-module-callbacks.md) covers command dispatch, archived hash fallback, result, serialization and minimum version, snapshot preparation, step gates, speed, water and damage. [Registration access](fledge-sim-registration-access.md) covers shared ownership, save pools, declarations, host characters, injury and line of sight. Module and service lookup and the public name are exercised here. This does not release the native include from `engine/sim/Simulation.h`. Its C++ callers and Studio remain. No UI, transport or remote privilege policy changed.

## Checks

The existing native `nemi_physis_live_edit_test` reported PASS on macOS. The first sandboxed interpreter launch could not create compiler temporary files. Repeating on the configured build volume with write access succeeded. The Fledge tests use initialMap and command 51001 from `tests/physis_live_edit_test.cpp`, observe wind 22 through a save restart, restore wind 5, inject the competing wind 27 before wind 16 and reject speed 500. A separate timeline test accepts the project name and rejects a substituted game name.

Pinned `fledge test --interpret --filter` on individual modules in `tests/fledge/modules`, repeated with `--feature float`, passed 31/31 per mode. Counts include matching imported tests.

| Module | Fixed | Float |
| --- | ---: | ---: |
| field_permissions | 5 | 5 |
| field_changes | 5 | 5 |
| field_match | 1 | 1 |
| battle_duel | 4 | 4 |
| module_services | 2 | 2 |
| system_registration | 3 | 3 |
| module_callbacks | 4 | 4 |
| registration_access | 3 | 3 |
| step_timing | 4 | 4 |

No complete engine rebuild, Studio interaction, network test or benchmark in this stage. Next, use the service from the Studio owner when that client migrates and verify its document and epoch guards separately.
