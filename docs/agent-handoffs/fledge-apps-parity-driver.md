# Reusable two-match comparison

Implementation f20a58b0fa.

Compared engine/livepatch/LuaTwinParity.h and tests/livepatch/lua_twin.cpp.
The library accepts a factory, module sources, a tick count and an optional
driver. It checks the starting state before calling either driver, issues
commands on side 0 then side 1 before stepping either simulation, and
compares state without reload metadata after each step. A no-twin library
call can succeed. The CLI applies its own stricter selection rules.

Source discovery uses sorted directory traversal, reads only requested
modules and keeps empty streams distinct from missing sources. Differences
cover scalar and array keys with the original 32-entry limit. Initial
mismatch returns before collecting runtime errors.

The original livepatch_lua_twin test built and passed. Initial Fledge
checks caught unsupported inline block callbacks and missing factory
type information. The corrected headless_twins suite passed 12/12 fixed
and 12/12 float including the new source filter. The compiled arm64
Strategy runner passed CLI and Income and matched all native Income
reports including reset, empty and oversized sources and duplicate
discovery. This binary preceded extracting sources_for from the CLI.

Only the comparison owner is ready. Custom C++ modules and the remainder
of NativeLua are separate work. The native livepatch test and the
compatibility headless runner still consume the header.
Progress before marking the owner was 31.3% switched and 57.5% written.
