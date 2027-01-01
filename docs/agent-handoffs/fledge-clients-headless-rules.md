# Headless project rules and twin diagnostics · 2026-12-29

Implementation 725624a47a.

Started at `ec2dd12e58`. Compared `apps/headless/main.cpp` loadRules and
luaTwinParity, `engine/livepatch/LuaTwinParity.h` and the existing
`tests/fledge/rules/lab_rules.fdg` port of the six lua_lab handlers.

For a headless build, add `--rules tests/fledge/rules/lab_rules.fdg
--rules-project tests/checksums/games/lua_lab` to
`python3 tools/fledge/build_battle.py --app headless OUTPUT`. Only the
build's staging folder receives the project module and binding.
`game/headless_rules.fdg` checks entry order and source digests for the
scripts and their statically discovered require dependencies. Every
match, replay and playtest twin receives fresh rule state. The generic
binding continues to reject unknown scripts. This first packaging route
requires an explicit scripts list in the top-level rules document and
Lua sources under scripts/. Scripts introduced by a map or an include
that change that list fail closed. Selecting a port remains the builder's
responsibility. A digest identifies the corresponding source revision
and cannot prove that the selected port implements that source.

`python3 -B tests/tools/fledge_headless_rules_test.py` staged lua_lab with
the real register(s) and passed. The chain_heal action was present,
match and replay checksums agreed at all 20 steps, and changing lib/grid.lua
was refused. Direct filtered `headless_rules_test.fdg` passed 2/2 each in
fixed and float. A standalone C++ probe called findLuaTwins on duplicate
pulse filenames and LuaTwinParityReport::toJson with the same refusal.
Its first file and exact JSON matched the Fledge test.

Actual C++ versus Lua parity remains unavailable in a standalone Fledge
build. `game/native.fdg` has only the hooks field, with no NativeStore,
C++ hooks or live Lua replacement. `game/headless_twins.fdg` discovers
native twin files and returns code 1, ok=false, ticks=0 with missing
and refused IDs. No Fledge self-comparison is accepted as Lua parity.
Keep the original runtime for that CI check. No full executable build,
native twin execution or all-module suite in this stage.
