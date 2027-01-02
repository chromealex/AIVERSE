# Partial NativeLua command replacements

Implementation b2eae103b3.

Previous clients implementation ab4f051af6. The shared progress report
was 31.3% switched and 57.8% written before landing.

## Dispatch

In engine/game/NativeLua.cpp lines 255–277 each missing handler calls
the base module. A script command error rejects the order, a filter
error allows it. Native.h binds a filter into the command hook mask.
Native.cpp compares hook masks when changing linked versions.

A Fledge module factory can now call native_registry.legacy_orders
immediately after legacy. It supplies optional script and filter callbacks
over the same state maps as setup and direct commands. The filter can
change the working order. Script callbacks receive detached definitions
so they cannot rewrite costs or argument bounds before payment.
native_code.offer enforces filter presence and protects definitions for
replacement handlers. Existing twin_hook captures and restores these
callbacks, including a return to static code.

## Evidence

A temporary C++ probe linked with the existing engine libraries in both
numeric modes called makeLuaTwin on a bound meter module. Its filter
incremented the first argument from 1 to 2. A direct command used
parameter 3, then the script command requested buy. Both builds returned
the same direct, filter count, card total, allowed, accepted and error
count for the three sources in tests/fledge/modules/native_fallback_test.fdg.

| Source | Direct | Filters | Card | Allowed | Accepted | Errors |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| PARTIAL | 30 | 1 | 2 | 1 | 1 | 0 |
| VETO | 3 | 0 | 0 | 1 | 0 | 0 |
| FAILED | 3 | 0 | 0 | 1 | 0 | 2 |

The pinned interpreter passed both new tests in fixed and float through
match_setup and match_run. They cover payment, mutation isolation, ordinary
and shared restores, duplicate registration, static restoration, incompatible
offers and a linked command replacement. Fixed regressions passed for
native_code (3), native_relink (2), native_dispatch (3) and native_commands (4).

The first twin_orders run passed 3 of 4. Its refusal assertion omitted
the source location. The same one-line buy handler with choice 2 printed
`[lua:income] script_command: income.twin.lua:1: refused` in both C++ builds.
The updated assertion keeps the full diagnostic. All four tests passed
in fixed and float after that correction.

NativeLua.cpp stays open. This covers the supported source importer and
linked Fledge factories. General Lua VM compatibility remains separate.
