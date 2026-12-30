# Compare the native Lua sandbox at the headless process boundary
Apps, claude/project-thread-85kgdi.
Implementation fc01c1753c.


Ran the original Income executable before rebuilding Fledge. Tested
game.random, math.random, print and game.log using seed 37. The same
hook reads a fixed draw, variable integer intervals and formatted values.
The native comparator writes four lines to stderr even under --quiet.
Both executables matched all bytes and the JSON reports in both modes.
Drawing from the RNG is deliberately different from unmodified Income,
so tick 1 divergence and exit 1 are required for this probe.

Rebuilt macOS x86-64 nemi_headless and ran fledge_headless_income.py with
both programs. Original Income stayed identical over 42 ticks. The capped
and edited hooks diverged at ticks 21 and 1 as expected. Payload errors,
reset and duplicate selection passed. See fledge-clients-twin-sandbox.md
for the module checks. This covers the CLI twin comparison. Playback,
playtest and desync tools still need their own output comparisons.
