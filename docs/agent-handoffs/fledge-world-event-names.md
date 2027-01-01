# Lua event names in the native script host

Base `f90c9f23ca`, implementation `073f8e1f59`. Last shared progress was
31.3% switched and 58.4% written. This covers the event catalog only.

## Ownership and lifetime

`engine/fledge/game/script_event_names.fdg` owns the 109 names previously
listed in both Script.cpp and rule_scripts.fdg. The latter still controls
handler precedence and the "event" fallback. The exported table is indexed
by event ID and leaves slots 0, 76 and 101 through 106 empty.

`engine/game/Script.cpp` builds an immutable index once, owning one string
per event in an unordered map. Its keys also supply the stable C string
addresses for the direct ID lookup. No exported buffer is retained. The
first call initializes the function-local static, subsequent lookups need
no Fledge call. Unknown IDs return null and unknown names return -1.

## Evidence

- `tests/fledge/modules/script_event_names_test.fdg` passed 2/2 each in
  deterministic and float on 7e23e18aa9 with the full module dependencies.
- `python3 -B tests/tools/fledge_event_names.py` compared both actual
  Script.cpp lookup pairs with the enum from the base revision. It uses
  Git history, FLEDGE and temporary staging under TMPDIR. The small
  Release export includes the real catalog and just the EV_ constants
  from components.fdg. All 65,536 IDs, 109 names, embedded NUL suffixes,
  unknown names and pointer stability across thread cleanup passed.
- Initial lookup including construction measured 53.5 microseconds.
  Over nine alternating samples of 446,464 lookups, median ID lookup
  fell from 8.929 to 0.508 ms and reverse lookup from 63.697 to 3.955 ms.
  This measures the isolated host adapters, not full match throughput.

## Integration

The integrator adds `nemi_game_fdg_event_names` returning
`script_event_names.by_type()` to the game exports, regenerates the
library and checks the linked host. No shared generated files changed
here. Script.cpp as a whole remains outside Ready.
