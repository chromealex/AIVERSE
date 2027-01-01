# AI6 timeouts, command windows and deferred sends

Implementation 1e5a5e3ecd.

Base `630d088430`. Latest measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared calcTimeout, actionDetector, ai6Worker and checkDefeat in
`games/bunker-wars/native/bw-ai/BwAI.cpp` with
`engine/fledge/game/bw_ai_worker.fdg`. The detector counts executed
send and upgrade commands, excluding the current player, configured
bots and seats with ComputerPlayerState. It clips its cursor when
history shrinks and averages the best period of two adjacent windows.
A quiet window clears the average. AI6 clamps it to profile limits and
uses the midpoint for zero. Other algorithms draw one random value.

A due send uses the current point snapshot and reserves through
bw_ai_commands. A failed send cancels the surviving members of its
batch. Cleanup releases reservations in order, even for an earlier
member that was still waiting. Defeat checks share a clock advanced
once per entry. Every due check draws a roll, including zero chance.
The existing script decision and host submit the surrender order.

`tests/fledge/modules/bw_ai_worker_test.fdg` passed 4/4 fixed and
4/4 float with the pinned interpreter filter `bw worker` in a temporary
engine package with the game battle, ranks and script modules. Cases
include window rollover, cursor truncation, local and configured bots,
random state, a delayed batch invalidated by a prior send and surrender
timing. No native run or full match here. Next compare a complete
controller across resume with pending sends and a partial command window.
