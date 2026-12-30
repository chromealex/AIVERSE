# Restore all installed RTS templates before tick one

Implementation f08c9b97e5.

Before fcc533fe45 the new compiled regression failed only for road_race
in both modes. The in-memory snapshot passed, followed by a corrupt
module error. Both old C++ builds failed at the same point. With restore
requested at second one all four executables reached tick 300 with sums
798df50edf6cbc40 in float and 59e51637f5cf361f in fixed.

After the fix, rebuilt the standalone macOS headless targets. CTest
passed 4/4 on x86_64 float and 5/5 on arm64 deterministic. Each ran
fledge_headless_catalog_restore on all 30 installed templates from tick
zero with shared snapshots, serialized and fresh serialized loads. The
fixed runner also passed 32/32 opening checks. The CMake selection
matrix passed after enabling road_race in float.

For the old C++ reference only, fledge_headless_float_catalog.py now
offers --legacy-road-race. The default comparison still requires tick
zero. Repeated the road_race comparison with native_restore_second=1
and Fledge at tick zero. Playback, rejection of foreign recordings, save
and AI bytes, report, continuation and logs agreed for 300 ticks. This
was a single-template rerun following the 29 successes in the previous
stage. The old native bug remains. No recorded checksum changed.

Next compare project-specific factories and imported scripts before
retiring the native fallback. The policy still checks the checkout,
platform, project location, native overrides and build architecture.
