# Direct Fledge rule registrations for standalone matches

Plan 0b83b63ec7, implementation f2ea39f2cd for 6.0.0.

Run python3 -m tools.fledge.migrate_rules PROJECT NEW_FOLDER to copy a
stock simulation and remove the verified Lua simulation sources from
the copy. It handles the nested bench project too. For a headless copy
of scripted or perk_arena, --omit-stock-views explicitly omits the stock
notices or level-up Lua view after checking its bytes. The presentation
port is outstanding. Keep original projects for clients and old replays.

Rules and maps may now declare e.g. "fledgeRules": ["boss_arena"].
The ordered IDs select existing Fledge callbacks before any wizardData.
No Lua chunk or placeholder hash is needed. Rules run before map entries.
Lab and bench each stand alone. Do not mix extraction with scripted,
repeat IDs, supply simulation scripts or attach an explicit project binding.
Actor and the old C++ host refuse this input. The validator and the
runtime both reject malformed registrations. AUTO reuses plain game or
view-only admission when there are no other script inputs.

## Acceptance

tests/tools/fledge_direct_rules.py RUNNER --compare NATIVE --templates TEMPLATES
compared deterministic Release arm64 with native 257968fad3. The first
six cases matched 200-tick logs, three restore methods, load and replay
within each format. An additional 21 bench maps matched logs and replay
at 40 ticks. All converted projects had zero Lua files. Modified stock
handlers were refused, including nested bench. The CTest entry runs the
two local fixtures without requiring a second executable.

Eleven alternating pairs, medians in ms, native followed by Fledge.
Elapsed includes startup and writing tick times.

| Registration | Tick 200 | Elapsed | 200 steps |
|---|---|---|---|
| lab | d26e09df573458e6 | 45.698 → 17.489 | 20.795 → 4.899 |
| bench | ac0f987a44eda3e7 | 54.940 → 41.384 | 31.132 → 29.064 |
| boss_arena | b45ea0bf236407c6 | 20.506 → 9.193 | 2.335 → 1.934 |
| perk_arena | 0622487af3d50606 | 25.023 → 13.482 | 6.203 → 5.002 |
| extraction | 2d94966eb7bed257 | 19.226 → 7.632 | 1.914 → 1.040 |
| scripted | 226913648588ce85 | 32.296 → 14.803 | 9.279 → 3.555 |

AUTO selection passed for all six in fixed and float. Two module groups
with overlapping dependencies passed 421/421 and 392/392 respectively
in fixed and float, JIT and interpreted. Native script_data passed. Old
built-in, mapped and composed lab reached the original checksum. Both
direct Wizard maps passed restore, replay and load again.

Progress remains 31.4% switched and 59.9% written. Native fixtures are
still required for comparisons. Next move client state across MatchSession
and port the two presentation scripts before switching template defaults.
Keep OFF and unsupported AUTO hosts until their full replacements pass.
