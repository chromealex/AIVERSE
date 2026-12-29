# Gather Lab interoperability test

Implementation 82c555b859.

Based on 11b0cb001a. Progress before staging was 31.3% switched and
55.5% written. Compared the host options and the contention case with
tests/ecs_ai_gather_gamecore_test.cpp. The Python driver compares
original and Fledge logs, command counts, checkpoints, reports, replay
and cross-loading at tick 80. Cases cover the shipped example, bare
contention and each combination of the two optional advice modes.

Verified Python loading without invoking binaries. The two-tick fixed
interpreter test and all four advice configurations passed separately.
Next run tests/tools/fledge_headless_gather.py with the standalone host
and a C++ build using the original GatherModule.cpp. Its integration
assertions still need confirmation. No C++ was removed.
