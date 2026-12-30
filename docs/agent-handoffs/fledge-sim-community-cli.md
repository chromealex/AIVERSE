# Gather Lab community host command line

Implementation d871773ac2.

Branch `codex/nemi-dec29-port`, starting revision `efb57ddf0d`.
Tracker 31.3% switched and 56.0% written.

Compared both paths of `apps/headless/CommunityLlmHost.cpp`. Live mode
prints the spool as a filesystem path through std::quoted and the replay
filename as an ordinary string. The Fledge entry point now escapes the
spool's quotes and backslashes and flushes the line as before. Replay
uses neither the spool nor an inference provider.

`tests/tools/fledge_community_host.py` now exercises disabled advisers,
dialogue, strategy and both. It checks bad counts, existing directories,
a failed replay save, cleanup, the exact quoted line and playback through
both optional binaries. The zero-command fixture checks its replay header
against `engine/sim/Replay.cpp`. Separate single-bit changes in the final
checksum and tick 20 checkpoint exercise both exit-1 diagnostics.

Pinned interpreter probes passed in fixed and float modes. The tick
parser and quoted path passed 2/2. Session setup and the 21-step authored
fixture passed 4/4 including rejection of the disabled mode. Python
checked both mutation offsets against a synthetic replay in memory.
No native binaries, actual spool, external provider or full suite ran.
Next run the Python test with both executables on a supported platform.
This short no-provider fixture does not test a completed inference job.
