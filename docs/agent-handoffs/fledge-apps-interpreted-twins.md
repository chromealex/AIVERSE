# Embedded Fledge script comparison on 6.0.0

Source d72ccc3ff7, plan f2dfd94fc0. Build standalone headless from source with
`NEMI_FLEDGE_INTERPRETER=ON` and the pinned Fledge checkout. Place
`examples/native/income.twin.fdg` or the matching Pulse script from
`tests/livepatch/twins` under the project's native directory. Run
`--fledge-twin-parity --twin-ticks 300 --require-twins`.
This mode compares two matches, replacing the same system slot in the
second with a program compiled once and interpreted with JIT disabled.
The script host grants no optional capabilities. Limits are 4096 steps
and 1 MiB. The public C interface in engine/fledge/scripts/Interpreter.h
also accepts context-local callbacks from C++.

On macOS arm64 Release, tests/tools/fledge_interpreted_twins.py passed
Income and Pulse with the Pulse v1 build and its host library. Tests
cover 300 ticks of Pulse, an intentionally divergent second version,
missing and partial coverage, resource and field divergence, traps,
atomic grant cancellation and isolation of a C++ bonus callback.
A relocated executable and library passed Pulse without loader overrides.
The old 257968fad3 Income C++/Lua executable and this Fledge build both
matched their twins for 300 ticks at seed 37. Eleven paired runs after
warmup took median 19.48 and 11.58 ms respectively including startup
under concurrent build load. This compares the whole command, not VM
throughput. The earlier Pulse microbenchmark still favors compiled C++.

The optional host requires a single native architecture. Kit and
universal configurations refused it as intended. Linux was not run.
The local Rust static archive carries build paths through to the library.
Do not distribute that binary. Remap Rust paths before packaging and
scan again. No interpreter binary is committed.

Next, move the remaining production callbacks and scripts into this
interpreter, then remove the legacy language, compatibility code and
its build dependencies. This step only executes the two parity scripts.
Progress at d72ccc3ff7 was 31.4% moved and 59.9% written.
