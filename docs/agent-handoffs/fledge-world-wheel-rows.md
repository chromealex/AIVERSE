# Vehicle controller rows within a tick

Implementation a5b1d2edaf, following dc8ff95c69. Progress before integration
31.4% switched, 58.4% written.

VehicleControllers.h supplies the solver with settings, state, contacts,
inputs and telemetry. Both Fledge vehicle hosts now reuse only the
read-only settings when consecutive vehicles resolve the same type in one
DriveRules table. A new batch is created on every tick. Vehicle state and
wheel outputs remain independent. A value array of sixteen telemetry rows
mirrors the native fixed array.

wheel_rows_test exercises 120 ticks, braking, output ownership, all wheel
fields, and repeated tick refusal in both modes. The first test draft used
equality on a struct without that operator. The test now compares each
field. The seven integrated module suites passed including actor_match
after the shared-host fix 54319befbd. Original library_vehicles_sports
and its example passed via CTest. The first direct invocation lacked the
source-tree argument. Original driving_race_ passed 17 checks. Catalogue
and gameplay generation checks passed.

Release timing on seed 1 with workers 0 and a limit of 120 seconds.
The first nine-pair deterministic check measured racing at 71 ms instead
of 94 ms before this step. The final rotated matrix gave 73 ms vs 57 ms
original, 28 ms vs 25 ms for road_race. Same deterministic checksums.
This improves the previous port but both simulation loops remain slower
than C++. Investigate actor seats, history and controller work next. No
render output or device-specific performance was checked in this stage.
