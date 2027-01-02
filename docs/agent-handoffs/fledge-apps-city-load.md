# Virtual city load and rejoin loop

Implementation 61019f04d2.

Base 457746a3cc. In the integration tree progress.py reports 31.4% switched,
58.8% written. This stage does not replace the native city application.

The new game/city_load_run.fdg follows apps/city/main.cpp through runLoad.
The reader is scoped to the project. It composes includes, resolves the
selected map, applies the patch, verifies scripts and prepares additional
seats before starting the timer. The server accepts a compiled rule binding.
The report and thumb generator still use city_load.fdg. Moving the producer
to Fledge lets the same simulation own all local clients and the authority.
Disconnect counters survive replacement, as does each thumb's next input.
The host supplies the memory reading. The load API rejects nonpositive
player counts, counts above 250 and negative durations.

## Checks

The new city_load_run_test.fdg passed 2/2 with and without float. It checks
patch ordering, preserved nested fields, unknown scripts, missing maps,
input frequency and reconnect accounting. The first native driver had a
missing closing brace in its fixture JSON. The corrected driver runs the
original load code with the two output streams joined and the platform
memory field fixed to the macOS value of zero. It never opens a listener.

Run tests/tools/fledge_city_load.py with the arm64 reference build directory
and --release for each numeric mode. Each matched 48/48 output rows against
the C++ host using the pre-switch engine. Scenarios use seed 17, 1, 4 and 12
players, 7 and 10 Hz updates, both replication policies, a second map, extra
seats, a nested patch and reconnects. Compare all report fields except measured
durations and CPU share. Compare top types and reconnect counts exactly.
The first fixed 12-player Release trial measured 33 microseconds per tick vs
23 native. Scratch reuse alone did not close the gap. After the accompanying
city-vision stage the 1/4/12-player median step times were 2/6/23 microseconds
vs 2/8/23 native in both modes. These are medians of five reported averages
after a warmup, rounded to microseconds by the original reporter.

Next connect the command-line dispatcher together with serve, network bots
and the mirror. Keep native users in place until the other paths and the
continuous float trajectory in the city traffic report are verified.
