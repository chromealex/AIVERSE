# Offline command scheduling in headless reports
Apps, claude/project-thread-85kgdi.

Implementation a5410324b1. apps/headless/main.cpp replaySimulation uses the default offline role. engine/net/lockstep/Desync.cpp submits by value and engine/sim/Simulation.cpp fills tick and sequence. Route --desync-report through the shared lockstep report builder with an offline factory. Preserve the replay filename label. Ordinary playback still injects recorded frames.

tests/fledge/modules/headless_desync_test.fdg compared an unstamped seat change to a stamped one and an empty stream before and after the recorded delay. Checking only at tick 4 missed the error. Tick 1 failed on the old path. After the fix all five headless desync tests and the time_travel report test passed fixed and float.

Release ARM64 against 257968fad3. Recorded Skirmish seed 1 for 20 seconds. Prepended a seat change for slot 1 to computer, tick and sequence zero. Before the fix both report detail levels disagreed at tick 1 and saved state differed at ticks 3 and 7. After rebuilding all six --desync-diff comparisons returned zero, payloads after build identity matched byte for byte including saved state at detail 2. Unmodified recording at ticks 0,121,400 also passed all six comparisons.

At tick 400 with detail 2 and state, eight alternating pairs after warmup including process launch, median Fledge 25.19 ms vs native 38.49 ms. No other platform measured. 31.3% switched, 58.0% written. Next check remaining project admission restrictions before retiring the compatibility host.
