# Community host replay and file recording

Implementation 8f0c1e6394.

Base `c94b6a8303`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.5% written.

Compared `apps/headless/CommunityLlmHost.cpp` replay and live recording
against `engine/sim/Replay.cpp`. `engine/fledge/game/community_replay.fdg`
reuses `headless_replay` for composed data hashes and recording,
`headless_sums` for observations, and the shared v3 codec. The caller
supplies the build identity. Playback checks compatibility before files,
requires the game module and at most 100,000 ticks, and accepts only
sequenced player-zero reply commands before the recorded end tick.
It checks both checkpoint values and full checkpoint consumption.
It never starts the provider, calls the pump or queues a fresh reply.

The pinned compiler accepted
`tests/fledge/modules/community_replay_test.fdg` with `fledge check`.
Its offline cases use the example with dialogue enabled, a recorded
reply without an active request, a 20-tick checkpoint, a distinct
21-tick end, injected errors and failed file access. This exercises the
file protocol, not delivery through the conflicting 0x7ffe live-edit ID.

Execution is deferred during the build pause. Run
`python3 tools/fledge/module_tests.py community_replay` and exchange
native and standalone replay files with identical recorded paths and
build identities. Compare exit status and exact output on malformed,
divergent and complete input. No CMake or dispatcher changes here.
