# Battle sockets on macOS, 2026-12-29

Test commit `19c8836a30`, standalone host `bc5657fcaa`, compiler `daf7494932`.
Branch progress from `python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written.

Run `python3 tests/tools/fledge_battle_test.py "$BUILD_ROOT/battle-cli/nemi_battle" --loopback`
after building the ordinary fixed-point host with `tools/fledge/build_battle.py`.
Without the flag the original file and offline match tests still run.

Compared with `ping` and `control` in `apps/battle/main.cpp`, the datagram calls
in `engine/net/NetEnd.cpp` and the line format in `engine/net/server/BattleControl.cpp`.
A Python loopback peer checked the 32-byte request and returned the timestamp with
load 37. The host printed the address, elapsed milliseconds and load. A separate
TCP peer used hashlib and a disposable test key to verify status requests and
send signed JSON responses. For ok true and false the host preserved the reply
and returned 0 and 1 respectively. Both protocols passed, as did both offline
matches with consensus and no desyncs. No external server or production key.

The C++ battle executable still requires the removed direct control bot function.
This checks the Fledge host against local peers. A live hosted match and compiled
rule selection remain open before changing the CMake default.
