# Standalone Gather Lab host selection

Implementation 98a715a541.

Compared apps/headless/CommunityLlmHost.cpp against the Fledge live pump,
including the 20 Hz clock and two-tick request lifetime. Built the original
native host and ran tests/tools/fledge_community_host.py with both hosts.
Dialogue, strategy and combined replay, invalid arguments, checkpoint and
final checksum failures passed. Both queued at tick 162. Closing immediately
or advancing to tick 180 left no job directory. Both hosts replayed every
capture without a provider. The spool test invocation including imported
tests returned 164 passes in each numeric mode.

Default only on deterministic macOS arm64 with standalone headless. Four
configurations passed in a shared tree, deterministic, float, deterministic
and explicit OFF. Existing cached choices are retained. Run the same tests
on Linux before extending the default. No provider replies were submitted.
The shared command reservation described in fledge-apps-community-host
remains outstanding. Progress 31.3% switched and 57.5% written.
