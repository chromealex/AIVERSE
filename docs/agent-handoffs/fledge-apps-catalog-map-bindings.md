# Built-in simulation selection per map

Implementation 5c25a78649.

Script.cpp scriptFiles orders and deduplicates entries from rules and the
selected map. headless_rules.select_binding already dispatches each sequence
independently. AUTO now checks every listed map in the same project against
that registry. Shared imports have to satisfy every applicable pin. Unknown
sequences and edits to any simulation source still reject the project.

The mixed-map fixture in fledge_headless_catalog_auto.py failed before the
change. The catalog and lua_lab AUTO suites passed, including a same-mtime
edit to the second registration and an unsupported combined sequence.

Used a copy of the Golem Pit map twice with boss.lua and raid.lua as separate
map scripts and no rules-level scripts. Compared Release arm64 with 257968fad3
via fledge_headless_examples.check. At 15 seconds seed 7 fixed f38d87fde2855b03
and bd53215d9d4c4b7b, float 51cf2b8003e687e5 and 5a0fb694311851f1.
Byte-identical saves and AI data loaded both ways on all four cases.

The first 8-pair sample at 600 ticks had float raid steps 12.41 to
12.50 us with the same 9 ms loop. At match end, 24 alternating pairs
per case, seed 1 and one worker, fixed took 18 ms on both implementations
and float 16 ms on both. All checksums matched. Mean step metrics in us
were 13.51 to 12.86 and 13.25 to 12.78 fixed, 11.84 to 11.52 and 11.48
to 11.40 float. Tail latency still needs work. In the same order p95 was
22 to 23, 22 to 22, 18.5 to 20 and 18 to 19 us.

Progress 31.3% switched, 58.3% written. Profile the slower tail ticks and
keep the native host for unregistered game code.
