# Pulse parity through the command dispatcher

Implementation 7749181d8c.

Base 4f2f270d71. Progress 31.3% switched and 56.0% written.

tests/fledge/pulse/parity_test.fdg stages a temporary copy of the
Pulse game data and one original tests/livepatch/twins source at a
time. It invokes headless_cli.run with --lua-twin-parity, --require-twins
and --twin-ticks 300. Compared with tests/livepatch/lua_twin.cpp and
the two generated PulseModule.cpp files. No native build here.

python3 tests/tools/fledge_headless_pulse.py --parity passed all four
interpreter combinations of fixed/float and Pulse v1/v2. Each accepts
the corresponding source for 300 ticks and rejects the opposite one
at tick 1 with the expected pulse values 98304 and 196608. Initial
staging lacked the manifest and lock, then a concurrent correction
staged both twice. Use a single loop for both, and keep tool caches
inside the temporary package. Next exercise the modTwin rules path.
