# Automatic float headless for the tested RTS catalog

Implementation 408f1a1e0b.

Compared the C++ runner and the standalone CMake runner with
tests/tools/fledge_headless_float_catalog.py on macOS x86_64.
29 of 30 installed templates passed 300 ticks, checksum logs, replay
body comparison, own playback, cross-build rejection, save and AI bytes,
reciprocal continuation and the three restore modes.

The earlier comparison between x86_64 and arm64 was unsuitable for float.
In particular perk_arena diverged at tick 80 and topdown_arena at 40.
Both passed on x86_64. This result is specific to the tested CPU.

road_race failed on the native side at tick zero. Repeated the probe
independently with both runners in fixed and float. All four passed the
in-memory snapshot then reported corrupt module state on serialized
restore. Keep the existing deterministic selection and defer float there.

The default matrix and nine real CMake reconfigurations passed.
AUTO now covers 35 float and 36 deterministic templates, including
the five actor templates and voxel. No custom project was added.
Next isolate the failing serialized component and rerun road_race.
