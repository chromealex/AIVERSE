# Measure standalone C-only builds

Registration 476afe3a9d, implementation 7ab449c7d3 on the Income copy
series starting from 3e354a3022. The Release C-only runner passed the
Income CLI suite, but the original speed tool stopped on the missing
C++ Release flags. The root CMake project returns before enabling C++
and declaring the desktop size option in this configuration.

tools/fledge/headless_speed.py now checks effective C flags against the
native simulation flags for NEMI_HEADLESS_ONLY. Compiler identity for C++
still applies when both projects enable it. Numeric mode, Release flags,
architecture, compiler for C, extra flags, size settings and replay
signatures remain checked. Six tests in tests/tools/fledge_headless_speed.py
passed, including changed flags, compilers and missing desktop settings.

Run tools/fledge/headless_speed.py with the native runner, standalone
runner, Income project from fledge_headless_copies.py and
`--seconds 550 --repeats 8`. C++ reference 257968fad3 linked with
the original version 1 createIncomeModule registration using its CMake
Release flags and objects. Reused the corresponding reference cache for
build settings. Both arm64 runners used -O3 -DNDEBUG deterministic.
The C-only target was configured after ce615e9aad and before the
navigation edits. On 11,000 ticks with seed 1 the checksum was
e76bcf28977906a9. Median loop 17 to 8 ms, mean step median 1.225
to 0.184 microseconds, p95 2 to 1 microseconds. The separate integrated
desktop build checks the navigation changes.

Progress after integrating navigation 31.4% switched, 59.2% written.
Next repeat on a native float pair with the same compiler and architecture.
