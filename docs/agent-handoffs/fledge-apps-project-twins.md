# Standalone project selection with interpreter modules

Plan 9869508b3f. Implementation 9b39f9abbe. Target 6.0.0.

AUTO previously rejected both external games with local scripts. With the interpreter enabled, tools/fledge/headless_data.py now checks flat and nested module files against the declared IDs and tracks their inputs. apps/headless/fledge/Default.cmake retains that selection during rebuilds. Custom native factories still need a separate migration.

## Checks

- tests/tools/fledge_project_twins.py passed with source and kit selection, installer and rebuild guards. The first kit test selected the translated process architecture. The macOS fixture now requests the kit architecture explicitly. tests/tools/fledge_headless_data.py passed.
- Release arm64 deterministic source Income passed 4/4 selected CTests. Offline Pulse plus Income passed 5/5 including kit verification.
- Against original C++ 257968fad3 with corresponding factories, unmodified match checksums matched. Interpreter runs passed three restore checks, save/load and replay over 1200 ticks. Live sums were 1f24ece79f235315 and d615fca3bcd2763d respectively.
- Median elapsed time including startup and save, 23 alternating pairs after warmup, seed 5 and one worker. Income 18.99 to 11.20 ms. Pulse plus Income 19.03 to 11.48 ms. Checked all four balances at 300 and the Pulse counter where present.

Progress remains 31.4% switched and 59.8% written. Next review the remaining native project factories and reload requirements before retiring the mixed host.
