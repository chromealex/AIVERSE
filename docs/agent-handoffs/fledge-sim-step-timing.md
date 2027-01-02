# Wall time of completed steps

Implementation 8e38b005c3.

Compared `SimulationStepTiming.h`, `Simulation.cpp::stepWithInput`,
`Rollback.cpp`, `ScenarioTimeline.cpp` and the StudioHost frame scope at
`52f582ab92` on `codex/nemi-dec29-port`.

`game/match_run.with_step_timing` takes the caller's runs, a reusable
millisecond sink and the frame callback. The default clock is monotonic
nanoseconds. Restore previous sinks in reverse order on return or failure.
The timing metadata stays out of saves, hashes and moments. No timing list,
clock call or closure is added to ordinary unmeasured steps. The bounded
system profiler keeps its own clock and sample limit.

Both rollback and timeline tested readiness before input and again inside
step. A gate that admitted only once caused both new interpreter scenarios
to fail. They now admit once, take the start time before preparing input,
then finish timing immediately after incrementing the tick. A blocked step
does not sample the clock.

The `Step timing` filter in `tests/fledge/modules/step_timing_test.fdg`
passed 4/4 fixed and 4/4 float. The rollback test returns early in float,
which has no lockstep. The tests cover nested failure, two matches, blocked
steps, profiling, network input duration and live timeline admission. No
native, Studio or full-suite runs here.

The original C++ scope captures every simulation on the calling thread,
including one created during a frame. The Fledge caller supplies its matches
explicitly. Keep the header outside Ready until Studio binds its frame and
accounts for newly created runs too.
