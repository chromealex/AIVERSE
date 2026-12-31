# Strategy v4 in a relocated project

Base a4ac856d04. Registration 11a85a32bc. Regression 5ce3d3927e.
Shared port progress 31.4% switched, 59.3% written.

The existing tests/tools/fledge_headless_strategy.py fixture copies the
installed Skirmish template and all of examples/native/strategy to a
directory called skirmish. The added check_copy runs from a separate
project with a space and Cyrillic characters in its path. It verifies
all seven factory files under the project's own native directory. The
rules contain only strategy_demo, command 32768, with config.rate set to
37 instead of 1. The test compares against the original rate's trace to
detect an accidental switch back to the installed template.

Compared examples/native/strategy/Strategy.cpp setup, rate bounds and
tick with the generic project_native.fdg and game/strategy_demo.fdg.
Both use the same ID and v4 state. No runtime change was needed.
This tests execution. Configure-time selection and replacement guards
are separate from the CLI check.

## Checks

Run python3 -B tests/tools/fledge_headless_strategy.py "$FDG" "$NEMI_TEMPLATES_DIR/skirmish" --native "$CPP"
and repeat with the two float runners and --float.

- Seed 3 at 240 ticks gave 928f3394db1eca64 in fixed (arm64 Fledge and
  x86_64 C++) and 74bef79d53081f90 in float (both x86_64). In each pair
  logs, saves and bot sidecars matched byte for byte. Both programs loaded
  their own and the other's save, and replayed 18 commands with 12 checkpoints.
  Both refused 1001 with the native rate diagnostic and exit code 2.
- Existing seed 7 comparisons still passed at 300 ticks, 297f5c122bf2d30c
  fixed and c4ac702e7bfe705a float.
- Standalone arm64 fixed and float without --native passed both rate 1
  and rate 37 with the same respective final sums. The test pins the
  fixed checksum only. Float interop requires a same-architecture pair.

All runs used existing executables. No CMake, catalog, generated code or
kit changed here. Next run the integrated AUTO selection tests against
the copied native tree and reject a substituted source before launch.
