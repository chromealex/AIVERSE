# Bit-pattern arithmetic for compiled rules

Implementation 765835c8b2.

Compared engine/game/ScriptIeee.cpp and tests/tests_world.cpp. script_ieee
provides both numeric widths, canonical NaNs, comparisons, conversions,
finite dot products and squared distances. It reuses script_float for the
rounded product sum, steering and segment traversal. A compiled caller
supplies a cell predicate and calls require_environment on each executing
thread. The Lua host previously enforced this check lazily in the VM.

All five rule ieee tests passed with the pinned JIT in fixed and float.
They include the native literal vectors, subnormal and rounding probes,
invalid coordinates, nonfinite steering and overflow. Negative environment
cases feed altered operands, without changing the thread rounding mode.
No optimized executable or alternate architectures were tested.
Keep ScriptIeee.cpp outside Ready until actual Lua consumers have moved
and the per-thread guard is integrated into their compiled entry points.
