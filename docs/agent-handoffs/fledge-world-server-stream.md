# Streamed collision during server adjudication

Implementation 37d625cf42.

Base 5a68ebbaa0. Shared progress 31.3% switched and 57.6% written.

## Native comparison

apps/server/GameData.cpp replays commands until the requested tick or a
winning result. Simulation::stepWithInput can stay at the same tick when
ActorHost::readyToStep lacks collision pieces. makeArbiter has no deadline
and does not install a content reader. apps/headless/ActorRunner.h installs
the reader and waits up to 30 seconds per tick with 1 ms sleeps.

A temporary Mac x86_64 fixed C++ probe linked the existing nemi_net_tests
libraries. It loaded examples/world/streamed through loadMatchData. The
original manifest names module actor, which makeSimulation rejects.
Starting the supported game module with the same rules and map at seed 9,
60 Hz, input delay 2, Replay role, the first step without a reader left
tick zero unchanged. After setContentReader and the ActorRunner retry
loop, 32 waits occurred before the first tick in this run. The count
depends on scheduling. The three checksums were 5388028460447097912,
11118301913665453022 and 12746915764554517327.

## Changes and checks

The server_stream test first verifies the rejection of the original
manifest. It then supplies a game manifest in memory and loads the
original rules, map and chunks from the same directory. Before the
change, the first poll already returned a failed verdict. It must now
return no verdict yet. All three native checkpoints match in fixed mode.

game/match_judge.fdg retains the streamed actor from the existing launcher.
A pending step keeps the tick, commands, checkpoint cursor and deadline.
When the server asks for a time slice, the first pending step returns
control without sleeping. A synchronous poll sleeps 1 ms between retries.
A successful step resets the deadline. Elapsed time beyond 30 seconds
of waiting fails with ActorRunner's diagnostic. Cancellation, rejected
commands and completed trials close the collision stream. An individual
file read or simulation step still runs to completion within one poll.

Pinned interpreter server stream passed 3/3 fixed and 3/3 float. Missing
chunk tests inject a monotonic clock to exercise both timeout paths,
including the exact deadline boundary, and stop a pending trial twice.
Float checks completion and errors without comparing fixed checksums.
Existing fixed server data and Server parity passed 5/5 and 4/4.
JSON validation and git diff --check passed. No live sockets, packaged
server or full CTest run. Next verify pending streamed trials alongside
other active rooms in a compiled server.
