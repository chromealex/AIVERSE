# Application scenarios, sessions and final match rewards

Base 6d5948df1b. Registered in 37c6b8f65d, implemented in 339adb6ba0. Base integration progress was 31.4% switched and 58.7% written.

## Contract

- `engine/fledge/app_scenario.fdg` follows `libraries/include/nemilib/app/Scenario.h`. Every tick validates both lists before applying actions in order. The host receives immutable tick, action and payload values and reads metrics after the actions. A missed check still calls the reader. A failure sticks until an explicit reset for a new run.
- `app_session.fdg` mirrors `Session.h` including lobby versus playing resume, ticket changes, saturated deadlines and ordered packet acceptance. Only a new connection resets the sequence gate. No transport is installed.
- `app_match.fdg` covers `MatchBridge.h`. Hosts must grant only after authoritative completion. The generic callback receives the original operation key with byte counts, empty cost and one reward. Invalid envelopes have no result. The concrete adapter reuses meta_config, meta_data and meta_economy. It publishes only a committed revision, following `engine/meta/Service.cpp`. Failed CAS leaves both the balance and receipt unchanged.
- Ready in `docs/fledge/sim.md` covers the three headers only. Existing native tools, examples and tests remain intact. No switch of production callers, network traffic, project packs or generated libraries.

## Verification

- Built and ran unmodified `tests/libraries/app_tests.cpp` and `tests/libraries/app_meta_tests.cpp` against the native headers and the existing engine link inputs. Both returned zero. A separate native Economy probe denied the second commit. The resulting trace was `CAS0 0 1 7 -1 -1 6 CAS1 7 CAS1 0 1000 match:2:я2::x`. The two -1 entries represent invalid envelopes.
- `tests/fledge/modules/app_session_test.fdg`, filter `app session`, 6/6 in fixed and 6/6 with `--feature float`. The tests cover the native results, invalid input, equal-tick ordering, sticky errors, recovery, UTF-8 keys and replay after CAS denial. `python3 -B tools/libraries/catalog.py check` validated 165 entries.
- Differential on macOS arm64, clang++ C++20 -O3 versus Fledge --release. Each of five processes measured only the loop with monotonic clocks, medians below. Open sha, start, retry and reconnect every 71 iterations from index zero, then try ticket epoch minus index modulo 3 with sequence index divided by 5. Count successes and emitted action name lengths. The reader returns metric byte length minus three. Both outputs ended at epoch 2819 and sequence 19999.
- One 100,000-tick run with build at zero and train plus units check at 99,999 produced 122829 on both sides. C++ 0.429 ms and Fledge 0.438 ms. Moving due actions and metrics out of the idle path reduced Fledge from 1.541 ms without caching validation.
- 100,000 three-tick runs of the test fixture produced 1422818 on both sides. C++ 1.667 ms and Fledge 3.833 ms, down from 5.743 ms. Callback-heavy runs remain slower. Measure before switching a short-scenario benchmark. No full engine or merged-tree gate was run here.
- During development the compiler rejected conditional expressions written as statements, string-bearing value structs and an untyped lambda. Final code uses scalar callback arguments and typed closures. Next step is consumer integration with the existing command and durable storage hosts.
