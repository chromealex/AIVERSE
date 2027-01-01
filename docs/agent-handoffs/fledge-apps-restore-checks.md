# Shared headless restore verification

Source 3ae924c4c8, generated API 6301d84139, plan 72a43c778e.
engine/fledge/restore_checks.fdg owns interval validation, the order
of snapshot, serialized and fresh serialized runs and the first mismatch.
game/headless_restore.fdg and the legacy apps/headless/main.cpp use
that policy. The native adapter still owns native Match objects and
catches exceptions before crossing the callback ABI.

tests/tools/fledge_restore_checks.py passed all eight scenarios with
the 257968fad3 arm64 reference and the standalone 6.0.0 build. Median
wall time including startup over 17 paired Release runs of the 300-tick
verification was 172.254 ms original and 93.466 ms standalone during
a concurrent build. The separate mixed OFF path passed the eight cases
and tests/tools/fledge_headless_interop.py with 22 commands, 15
checkpoints and checksum 3c15a646098c2951. Its earlier nine-run medians
were 1671.201 ms before and 1676.964 ms after. The mixed configuration
does not meet the speed requirement and is not the replacement path.

The combined nine-module suite passed 416/416 in each of JIT and
interpretation with fixed and float numbers. Next remove the native
adapter only after the remaining projects can select standalone.
Progress on the merged port was 31.4% moved and 59.9% written.
