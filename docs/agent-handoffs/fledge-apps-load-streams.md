# Compiled AI sidecar failures and cross-runner replay

Implementation 1183fea637.

Extended tests/tools/fledge_headless_interop.py after b595198e31. On
deterministic Skirmish the root standalone and native x86_64 runners
produced identical stdout and stderr for bad hex, rejected state and
malformed JSON in an AI sidecar, with and without --quiet. All failures
returned 2 and left no replay. Both runners still read each other's good
saves and replays and reached 3c15a646098c2951 at tick 300 with 22 commands
and 15 checkpoints. This comparison used the default seed 7 of the driver.

Progress 31.3% switched and 57.5% written.
