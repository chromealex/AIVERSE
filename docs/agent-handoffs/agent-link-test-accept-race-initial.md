# The editor_agent_link test no longer fails at random on a slow machine

Branch `fix/agent-link-test-race`, base `main` at 25a0faacfc. Code commit d90e57f81c.

## Problem

`editor_agent_link` failed in the Windows MSVC jobs of #621 and #625 with `agent_link failed line 119: server.clients() == 1`.
The test connects a second client, sends an over-long line from a thread and polls while `server.clients() != 1`. The
server accepts connections only inside `poll()`, so before the first poll the count is still 1 and the loop ends at once.
The whole check then depends on the 100 ms `settle` that follows.

## Change

The test polls until the server has both clients, then starts the writer. `Net.cpp` is not changed.

## Evidence

With a counter in the old loop it ran 0 times in 5 of 5 runs on Windows. The failure itself did not reproduce locally:
the old and the new test each pass 360 of 360 runs on Windows MSVC, up to 80 at a time.

## Not run

Linux, macOS and the Mac quick gate.

## Next step

Review; squash into main.

## Mac verification, 2026-12-16

At a2f9fc8f2815757935eb1d1883e1f946101b1819 AppleClang built
tests/editor/agent_link_tests.cpp with apps/editor/core/Net.cpp
in C++20 with warnings as errors. All 20 consecutive executions
passed using a dedicated temporary directory. No source changes
to Net.cpp. The result is recorded in docs/evidence/agent-link-mac-635.json
and its companion log at d9fec158a4f84dc807312135f32d50c309f4e452.
The feature manifest passes partial compliance. Hosted verification
and the combined Mac quick run are pending. Recheck CI before squash.
