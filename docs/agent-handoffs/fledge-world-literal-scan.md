# Lua float literal admission for native Script

Base `e00e9b4c43`, implementation `2c1e2309b9`. The last shared
`tools/fledge/progress.py` figures were 31.3% switched and 58.4% written.
There is no new Ready claim for Script.cpp.

## Ownership

`engine/game/Script.cpp::findFloatLiteral` passes the complete byte count
to `nemi_game_fdg_float_literal` and copies the diagnostic into its owned
string. The Fledge string ABI may copy input. The surrounding Sim guard,
chunk name rewrite and Lua loader remain unchanged.
`engine/fledge/game/lua_tokens.fdg` now has one scanner for the existing
named error and the native `line N` format. A backward check for a digit
adjacent to a dot or followed by an identifier byte rules out impossible
matches before the lexical walk. This includes the x of hex tokens.
Possible matches still undergo the full scan, including quotes, escapes,
comments, long bracket depth and physical LF accounting.

## Evidence

- `tests/fledge/modules/lua_tokens_test.fdg` passed 10/10 in each of
  deterministic and float using the pinned 7e23e18aa9 interpreter in
  temporary staging. New cases cover escaped LF, NUL, overlapping long
  delimiters and the distinction between an empty name and no name.
- `python3 -B tests/tools/fledge_literal_scan.py` uses FLEDGE and TMPDIR
  on the configured build volume. It requires the base revision in local
  Git history. It compiles the original scanner from that revision and
  the new wrapper with an isolated Release export of the actual module.
  All 30,012 byte-for-byte comparisons passed, including nine Lua Lab
  and Income scripts, binary input and 30,000 seeded fragments.
- Repeating the nine accepted scripts to at least 4 MiB per sample,
  medians of nine alternating measurements were 5.100 ms C++ and
  3.301 ms Fledge including the ABI call. Before the fast rejection
  pass and bounded cursor optimization the first comparison measured
  5.136 ms C++ and 10.852 ms Fledge. These are scanner timings only.

## Integration

The integrator supplies the generated header include and the
`nemi_game_fdg_float_literal` export from `lua_tokens.float_literal`,
then regenerates the normal library and tests the linked host. The
isolated probe did not build the full engine or update tracked outputs.
