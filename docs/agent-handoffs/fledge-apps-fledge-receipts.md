# Accepted Fledge script receipts

Plan bbe04dab0d, source 01cd02f545, release 6.0.0.

tools/agent_bridge/pack_logic.py fledge:pulse --script FILE preserves
the exact UTF-8 bytes for an interpreter-enabled host. A six-byte static
payload resets the script. Syntax checks belong to the interpreter.

tools/agent_bridge/store.py requires exactly one accepted source in the
manifest, either native/pulse.twin.fdg or native/pulse/pulse.twin.fdg for
Pulse. A Fledge edit does not need a companion C++ change. Project state
records script progression through required, recorded, committed and
in_build. The final status requires a passing FLEDGE report covering that
module for at least 300 ticks. tools/agent_bridge/carry_over.py takes the
language from the CLI prefix and checks an explicit bundle against the
store before changing the project. A direct API caller still supplies its
own evidence. This change does not add a mobile or web interpreter.

Checks on the Release headless from cd55dc12ff:

- tests/tools/fledge_script_receipts.py simulated acceptance in SQLite,
  rejected a substituted bundle before applying, carried the real source
  through a temporary Git branch, ran Pulse in the interpreter and verified
  a real 300-tick parity report through the store. No external device used.
- All 59 Agent Bridge tests passed, including 299 versus 300 ticks, reset,
  ambiguous locations, byte and line ending drift, and language mismatch.
- Structural feature check passed. The previous Release timings still
  apply because the bridge changes do not enter the game binary or tick.

Next address the exact Income copies in AUTO and the generic kit.
Progress 31.4% switched, 59.9% written.
