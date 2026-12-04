# Universal AI — Stage 13d standalone linker fix

Parent: c0d5fa7dafdf1ace01490df29639c127b3d613d2; branch feature/universal-ai-20261204.

## Confirmed failure
CI run 47420012876, job 145345936502, Public library contracts: linking aiverse_behavior_planning_tests and aiverse_behavior_context_tests failed with "cannot find -laiverse_engine". The standalone tests/libraries project does not define the engine target. AIVERSE::lib_behavior now depends transitively on AIVERSE::lib_diplomacy, which links aiverse_engine. Layer dependencies job 145345936243 PASS on parent.

## Fix
Pure behavior policy executables in tests/libraries use AIVERSE::gameplay_native, the existing standalone header interface used by other mechanics tests. Preserve every executable, test, strict warning flag, explicit Json/Fixed source, and real full-engine package link dependencies. No placeholder aiverse_engine target and no disabled tests.

## Verified
Exact committed BehaviorPlanning.h and BehaviorHtn.h blob hashes verified. Isolated trace parity PASS GCC 14.2, Clang 17 and ASan/UBSan: 4000 GOAP, 28 HTN, 96 BT comparisons per run, late breakpoint/reset and cycle bound. Minimal CMake reproducer reproduced missing engine library and passed after header-only interface selection. Evidence: docs/evidence/universal-ai-stage13d-trace-link-20261204.md.

## Remaining
Full standalone build/CTest and new HEAD CI NOT RUN locally. DNS still prevents checkout. Other CI jobs were running/queued before this repair; pushing a necessary fix may supersede them. Freeze this HEAD pending actual CI results. No merge before native, Studio/MCP, catalog and mandatory Mac gates.
