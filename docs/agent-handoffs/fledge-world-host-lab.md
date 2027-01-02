# Lab field thresholds and queued ability effects

Base `083dbd03ed`, target `6.0.0`. Plan `d171564503`, implementation `13748c354b`, generated library `3a06bd0ea0`.

## Contract

- `engine/fledge/game/host_rules.fdg` admits Lab. Borrowed matches reuse the matching fuel field, value and direction from the field configuration, including after a nested native callback. Standalone registration keeps its original behavior.
- Borrowed action JSON goes through its owner and returns to the Fledge handler as a document. Native compiled effects use the existing ScriptEngine queue across loans. Capture the argument document when queuing, then import the batch with operation 10 before ScriptTick. The host drains the batch once. This transient queue has the same lifetime as the previous native queue and is not a new save format.
- `tests/game/script_data.cpp` compares Lua with compiled rules. Check one hook through three stops and settled sessions, mutate a queued argument in the direct case, verify health 29 → 42 → 42 and apply a real ability payload for 42 → 49 → 49. A separate trigger checks the borrowed perk name and level in the log. `tests/fledge/modules/host_rules_test.fdg` checks reattachment, bad JSON rollback and one successful batch.

## Results

Mac arm64 Release. Script data, native system, query access and livepatch twin CTests passed. Compiled and interpreted fixed/float runs passed 366 checks each. Client linked and bundled with warnings, no interactive run. The feature manifest passed. Standalone checksum suite matched the saved native reference byte for byte, 108/108. The direct suite matched all 21 bench maps plus Lab and four stock templates, with restore, load and replay. Standalone was faster than the original in all seven paired cases.

`tests/tools/fledge_direct_rules.py RUNNER --lab-only --compare REFERENCE` pins 200 ticks to `d26e09df573458e6` and 1300 ticks to `3a0786557a6b55c0`. Snapshot, serialized and fresh serialized restore at 59 seconds crossed the first minute. Eleven alternating pairs, one worker, medians in ms.

| Reference → candidate | Ticks | Simulation | Wall |
|---|---:|---:|---:|
| Original 257968fad3 → standalone | 200 | 20.532 → 4.872 | 44.618 → 17.126 |
| Original 257968fad3 → standalone | 1300 | 250.708 → 43.116 | 293.106 → 72.169 |
| Mixed Lua 083dbd03ed → mixed compiled | 200 | 261.817 → 263.283 | 323.322 → 324.634 |
| Mixed Lua 083dbd03ed → mixed compiled | 1300 | 1696.327 → 1764.270 | 2087.575 → 2084.398 |

## Next

The mixed path still rebuilds script registrations and tables on each new session. It lost 4% in long-run tick time, so keep migration explicit. Move the stock Lab and bench projects to direct Fledge registrations with independent legacy oracles, verify the client and kit consumers, and remove substituted Lua sources. Wizard, client presentation, user-defined scripts and the Lua runtime remain. Progress is 31.4% switched and 59.8% written.
