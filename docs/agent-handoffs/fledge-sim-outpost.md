# Border outpost

Implementation 025994c245.

Base `41c8f488f6`. At handoff the engine is 31.3% switched and 55.7% written.

## Scope

`engine/fledge/game/outpost_rules.fdg` ports the `encounter` module in
`demos/campaign-encounter/native/EncounterRules.cpp`. The single saved
field `started` accepts only 0 and 1. The module takes its event snapshot
after the initial message. It leaves side counts, orders, targeting and
capture notifications to GameCore through `gameplay_actions.set_unit_owner`.
The original message text, recipient and wound indices are preserved.
A missing or dead captor suppresses a pending capture. A missing scout or
ordinary retreat produces the retreat message. Slot zero is neutral.
Malformed event pairs without an Owner component are ignored safely.

## Comparison

`tests/fledge/modules/sample_digest.fdg` follows the gameplay hash of
`tests/lua_port_parity_test.cpp`. It includes side stock, sorted variables,
message strings and entities in Unit pool order, leaving implementation
state out of this comparison. The native reference in
`tests/lua_port/baseline.txt` was recorded in deterministic mode.
`tests/fledge/modules/outpost_rules_test.fdg` loads the demo rules and
map and sends possession commands at ticks 40 and 300 with a two-tick
input delay. A second match resumes at tick 311 and compares simulation
checksums after every remaining tick. Two additional tests feed wounds,
capture, retreat, an unknown player, a dead guard and a neutral guard.

## Results

An isolated setup callback passed the fixed comparison. The first run
through project_modules exposed a missing allowlist entry for encounter.
The integrating agent fixed the list. The final direct
`fledge test --filter "border outpost"` passed 3/3 in fixed and 3/3 with
`--feature float`, with 247 unrelated tests skipped in each. Temporary
package-root test aliases were removed. All three seeds (1, 2, 3) ended
at tick 600 with result 0 and three messages. Each fixed run reproduced
`cc47b8e2a62a0bb7`. Float checks exercise the same branch and restoration
behavior without claiming a native float golden. No native build was run.
Next compare standalone headless saves with the native demo host.
