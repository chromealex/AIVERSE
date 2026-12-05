# Stage 13d — isolated trace parity and standalone link reproduction

Source HEAD: c0d5fa7dafdf1ace01490df29639c127b3d613d2

Exact Git blob hashes checked with git hash-object:
- BehaviorPlanning.h: eed4ebd99f1d8fbba9abce57dec4a3a3662dfa98
- BehaviorHtn.h: eeead837393af0392eca48c7eeb7a89825c8d970

An isolated C++20 harness compared status, cost and action sequence with and without trace across 1000 deterministic random GOAP inputs and 4 capacities (0,1,8,4097); HTN backtracking across 7 budgets and 4 capacities; BT across facts, budgets, feedback and capacities. Also checked recursive HTN work/depth refusal, trace cap 4096, late breakpoint match after 10000 events, and reset.
- GCC 14.2.0 -O2 -Wall -Wextra -Werror -pedantic: PASS
- Clang 17.0.0 same flags: PASS
- Clang ASan + UBSan -O1 -g: PASS
- Each binary printed: PASS GOAP parity=4000 HTN parity=28 BT parity=96 late breakpoint and reset

Actual CI failure: https://github.com/chromealex/AIVERSE/actions/runs/47420012876/job/145345936502
Public library contracts, linker: cannot find -laiverse_engine.
Minimal local CMake reproduction used equivalent interface target link edges behavior -> diplomacy -> aiverse_engine, no engine target, and the same exact headers and trace harness. Before change: ld failed with cannot find -laiverse_engine. After selecting AIVERSE::gameplay_native header interface: build and trace harness PASS.
This is a minimal reproduction, not a full standalone project run. Full checkout failed DNS; actual fixed CI and root native integration remain unverified.
