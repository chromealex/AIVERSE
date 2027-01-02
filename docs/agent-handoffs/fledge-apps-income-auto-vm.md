# Automatic interpreter for local Income factories

Base e32e2a6327. Plan 7372649126. Implementation 69e59fc309. Target 6.0.0. Progress 31.4% switched, 59.8% written.

The previous selector rejected any local CMake registration for automatic interpretation. The two exact Income inventories now qualify with a local runtime. A neighboring legacy Lua file never replaces the Fledge script. The owner remains compiled until --fledge-twin income is requested. Detached, typed and edited registries remain outside this automatic choice. Explicit interpreter settings still win. The project validator watches the script, rejects additional links and checks module IDs before accepting a local twin.

- Replayed the e32e2a6327 selector with the previous fixture expecting no interpreter. Built Release Mac arm64 desktop AUTO with a local Income registry and native client hot reload. Both build guards passed. The runner links libnemi_script with no Lua or C++ Income import.
- CTests fledge_income_interpreter_auto, fledge_headless_interpreted_twins and fledge_headless_income passed. Both numeric modes exercised for selection and cache changes. Real runner deterministic only. Generic offline kit passed factory, project and kit guards. The first Pulse test used an incomplete old kit and then an unbound Income kit. Both failed. A newly generated kit with the Pulse installer passed fledge_project_twins.py including offline checks.
- Against the original Income registration on arm64, seed 7, 1200 ticks, with and without the legacy test file, fledge_income_auto_parity.py passed logs, restoration, byte-identical save and AI files and reciprocal load at 67741af9658f5126. 25 paired launches took 18.84 vs 9.84 ms without Lua and 18.62 vs 9.48 with the legacy file present.
- --fledge-twin-parity --require-twins matched 1200 ticks. A live edit records source and has its own checksum 9f335d625279b530. Snapshot, serialized and fresh serialized restore each passed 60 tick checks. Load matched and replay passed 60 checkpoints. Medians over 40 rotated runs including save and restore with one worker were 19.67 ms native, 11.03 ms compiled and 11.88 ms interpreted.

Next check startup cost of the interpreter library for compiled-only runs. The general native host and legacy script compatibility paths still need migration.
