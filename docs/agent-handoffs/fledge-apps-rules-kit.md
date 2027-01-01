# Compiler-free headless with compiled rule bindings

Implementation b8a271c667.

Base 777965c583. Follow Script.cpp script ordering and reuse
headless_data.inputs and build_battle.rule_inputs. Supply --rules-project
and --rules to both headless_kit.py create and verify. The latter names a
Fledge registration or a JSON map index. An optional --rules-map selects
the map that contributes additional scripts for a single registration.
CMake uses NEMI_CONTENT_DIR, NEMI_FLEDGE_RULES and NEMI_FLEDGE_RULES_MAP.
The compiler remains required to produce the trusted local kit.

The kit covers source bytes, names, ordered map registrations and imported
Lua libraries. The manifest contains only the rule digest. A new kit is
required for changed project inputs, even data-only edits to these documents.
Protected projects and unported scripts still require the native host.

All six headless_kit tests passed. The two-map fixture rejects a changed
port, map, index, script or rules document and accepts a relocated project.
The real arm64 lab kit passed the compiler-free CMake AUTO fixture including
rejection of stale Lua and Fledge with timestamps restored.

Root CMake linked the Release arm64 deterministic lab runner from C sources
without the compiler on PATH. Compared against C++ 257968fad3. The normal,
composed and map-extended script lists matched d26e09df573458e6 after 200
ticks, 26 commands and 10 checkpoints. Both directions of replay and save
resume passed. Mutating library bytes or swapping script order was rejected.
headless_speed.py at seed 1 with one worker and 12 alternating pairs over
1200 ticks matched f781ce242b866112. Loop time fell from 251.5 to 108.5 ms,
step from 190.53 to 73.76 us and p95 from 440 to 272 us. Float kit execution
remains unverified. Next check the independent community executable without
the compiler. Before integration 31.3% switched and 58.4% written.
