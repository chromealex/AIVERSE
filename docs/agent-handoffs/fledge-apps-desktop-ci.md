# Standalone runner in desktop determinism jobs

Base c829a5e523, changes 653d5f3f6a and f18fe20c89. Tested with the
wide script budget fixes in 5513841e22.

The ordinary Linux Clang and macOS jobs install the locked compiler before
configuring the full desktop tree. They build nemi_headless separately to
keep the generated translation unit out of the largest parallel compile.
The CTest selection check rejects native fallback, disabled tests, another
bot binary and native-only match suites. The existing full desktop test
steps remain. Linux GCC and Windows continue to provide native checksums.
Network, community and battle executables keep their original native CI
selection while the standalone runner changes.

The scripts passed four installer tests and six runner selection and tool
tests. Parsed both workflows and checked Bash syntax for the changed steps.
A fresh Mac arm64 compiler and locked package installation configured a
full Release tree with 1526 registered tests. Built the ordinary headless
target with AUTO using program.c, gpu.c and four codec sources. The actual
CTest graph passed the same verification as CI. All 32 selected CTests
passed in 357.95 seconds including playtest, parallel_tick, shared_match
and ecs_derived Fledge cases. The full desktop suite was not run.

All 108 bot checksum rows matched native 257968fad3. The two project order
replays matched three checkpoints apiece. Eleven alternating pairs gave
median times of 20.65 to 8.61 ms for orders and 21.10 to 8.83 ms with
a limited command budget. Eight selected script and CLI module suites passed.

Progress remains 31.4% switched and 59.1% written. This changes execution
of the desktop jobs without removing the native compatibility host.
No remote workflow was started. Next verify hosted Linux Clang and Xcode
plus the retained Mac worker, then check the remaining desktop toolchains.
