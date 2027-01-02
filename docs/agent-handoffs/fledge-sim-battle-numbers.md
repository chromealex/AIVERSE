# Battle command numeric boundaries

Implementation 6400476ca4.

Base `570ebd920e`. Last reported branch progress before landing was
31.3% switched and 57.8% written.

## Reference

`apps/battle/main.cpp` uses atoi in splitHostPort, ticket slot selection
and the load settings for matches, players, seconds, tick rate, loss, RTT
and jitter. The expiration calculation casts the atoll result to uint64_t
before multiplying by 1000 and adding the clock. Only the match id and
load seed use strtoull. The previous importer used unsigned conversion
for every field.

On this LP64 host, the native signed conversions clamp to signed 64-bit
bounds before narrowing. At a fixed clock of 2000 ms and input
`9223372036854775808`, the native ticket expires at 1000 ms and the slot
is 255. The old Fledge values were 2000 and 0. For the port suffix
`9223372036854775809`, the old code accepted port 1 where native rejected
the address. Overflow behavior is a property of the measured runtime.
Other C runtimes can differ.

## Implementation and tests

`engine/fledge/battle_options.fdg` shares a signed-prefix conversion
between the 32-bit options and `engine/fledge/battle_commands.fdg`.
The magnitude still comes from battle_control._unsigned. The helper
checks for a digit after a single optional sign, clamps the magnitude
and returns the result bits. Match id and seed keep the unsigned path.

`tests/fledge/modules/battle_numbers_test.fdg` covers the example above,
negative overflow and unsigned high-bit values. The native oracle called
the host's atoi, atoll and strtoull directly via Python ctypes. For each
of 25 strings, it folded the low 32 bits of atoi, the accepted port or
zero, the low byte, the wrapped expiration and strtoull in base 10.
Using h = h * 65599 + value modulo 2^64 yielded 1037818886670928646.
Before the fix all three tests failed and the digest was
9153574406121581889.

Pinned Fledge check and format checks passed. Staged interpreter runs
passed in both fixed and float modes, including imported tests.
battle_numbers passed 23/23, battle_commands 26/26 and battle_options
15/15 in each mode. Both previous 4096-case digests remained unchanged.
The tests use in-memory transports and fixtures. No live keys or external
connections were used. No C++ executable or CMake target was rebuilt.

## Switching limits

The default network selection in `apps/server/fledge/Default.cmake`
still restricts automatic selection to the supported Skirmish layout.
`apps/battle/fledge/Default.cmake` gates on a compatible deterministic
desktop build, and the standalone server uses POSIX signal handling.
Other project installers, protected content and platforms need separate
checks. This stage leaves the selection and Ready lists unchanged.
