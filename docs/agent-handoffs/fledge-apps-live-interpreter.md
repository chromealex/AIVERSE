# Live Fledge ticks and saved sources

Plan 4119bdeeb3, implementation ba7e053c26, game bindings d02877786a.
Base c0daf1618a offered parity runs only. Build from the pinned source
with NEMI_FLEDGE_INTERPRETER=ON. Use --fledge-twin pulse or
--fledge-twin income for an installed module in a new match.
The command log stores the source at tick zero under fledge:<id>.
Replay injects these pieces at the recorded tick, bypassing input delay
only for those initial edits. State lives in the module fields. A code
edit cannot overwrite an active script. Returning to static restores
the original handlers. Traps stop the run before the tick advances.

The language is selected once per build. Interpreter builds reject
--lua-twin-parity and legacy twin edits. Use the existing default
configuration for old recordings pending migration. Each binding keeps
the current version and a validated candidate. The native host caps
live programs at 64 per thread and releases them on CLI exit.

Checks on macOS arm64 with compiler 7e23e18aa9:

- Three CTests passed for the deterministic Pulse v1 executable,
  including both script versions, the C++ extension and lifecycle
  probe, live save and replay, and parity with the selected installer.
  tests/tools/fledge_interpreted_live.py also passed with a 32061-byte
  two-piece script, snapshot, serialized and fresh serialized restore,
  no file at load or replay, and runtime and input failures.
- Income at seed 5 reached adfdb8864b703bf1 at tick 80 before and
  after loading its tick 20 save without the file. Replay accepted
  four checkpoints and one command.
- Compared Pulse against matching C++ v1/v2 binaries built with
  NEMI_FLEDGE_HEADLESS=OFF. Checked the saved NativeState counter
  after 1200 ticks, seed 5, max-seconds and save-at 60. Eleven paired
  median wall times including startup and save after warmup were
  20.25 vs 11.78 ms for v1 and 19.52 vs 11.88 ms for v2, C++ first.
  This measures the complete command, not individual VM instructions.
- The 18-module group passed 478/478 in all four combinations of
  fixed/float and JIT/interpret. Both native_target tests also passed
  with the interpreter feature on and off in both number modes.
  Generated game C passed syntax checks with both numeric defines.
  The structural fledge-apps feature check passed.

Next cover custom hook signatures, project startup scripts, commands,
filters and distribution kits. Do not remove the remaining C++ host
until those projects and protected content have a verified replacement.
The migration count remains 31.4% moved and 59.9% written.
