# World Processes standalone installer

Implementation f4fdd36a79.

Measured 31.3% switched and 55.7% written.

Compared WorldProcessesNativeModule.h and mapWithProcesses in
tests/world_processes_gamecore_native_test.cpp. game/process_module.fdg
installs the three basic groups in native order. No persistent fields in
the installer. Unimplemented groups and planetary pipelines fail explicitly.

process_module_test.fdg passed 1/1 fixed and 1/1 float in memory. Uses the
native component values on two halls instead of the external mushrooms map.
Verified 11 schemas, opt-out format 9 vs 10 in fixed, 15 in float, gas
250/50/500, sound 75 after five ticks, peer and post-load checksums.
Native cross-run still pending. Next wire extended groups in suite order.
