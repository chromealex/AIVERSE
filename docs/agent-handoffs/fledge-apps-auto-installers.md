# Default selection for two deterministic installers

Implementation b2411e6e67.

Compare the module descriptors in tests/fledge/pulse/native and
examples/native/strategy against the installers tested in the Pulse and
Strategy handoffs. Accept only the repository Pulse pair or installed
Skirmish with the explicit repository Strategy directory. Both require
a native descriptor, a Fledge installer and no extra policy file. Preserve
explicit opt-outs. Protected assets need the platform reader. AUTO keeps
it and forcing a standalone protected build now produces a diagnostic.

The 31-configuration cache reuse test passed with the pinned compiler,
including both Pulse revisions. The default policy script also passed
all three protected settings and forced rejection. The AUTO Strategy
build passed its Strategy and Income tests. At seed 3 the run reached
240 ticks. At seed 7 both C++ and Fledge replayed 300 ticks, 22 commands
and 15 checkpoints, final checksum 297f5c122bf2d30c. The separate Income
comparison, including a recursive helper, returned identical native and
standalone reports for the original, capped and edited scripts. Pulse
binary cross-replays were previously tested with explicit selection.
Progress 31.3% switched and 57.5% written.
