# Streamed world ownership on the network peer

Implementation 4d66686e95.

Base ca277e0329. Shared progress 31.3% switched and 57.6% written.

## Native comparison

An isolated Mac x86_64 fixed probe linked the nemi_net_tests dependencies
and used Rollback.cpp and Rollback.h from 2ac3fcbe8e, the parent of the
Fledge rollback port. The old pace_speed export was gone. For the probe,
the original generated f_speed_net_pace body supplied that symbol with
std::min and std::max. The speed rule in net_pace.fdg still matches.

As in the judge comparison, the example manifest names the FPS module.
The probe loaded examples/world/streamed with GameData.cpp, started its
rules and map under the supported game module with the project reader
from ActorRunner.h, and bound a lockstep peer. Seed 9, rate 60, delay 2.
Slot 1 submitted forward 1000. Waiting for collision took 62 retries
in this run. No input frame left before admission. The first three
frames were 2, 3 and 4 with command counts 1, 0 and 0. Confirming
ticks 0 and 1 followed by resendUnconfirmed sent those frames again.
Confirming tick 2 without the predicted input caused one rollback and
one repeated step. The peer stayed healthy.

| Tick | Native and Fledge |
| --- | --- |
| 1 | 5388028460447097912 |
| 2 | 11118301913665453022 |
| 3 predicted | 6179498716618788169 |
| 3 corrected | 12746915764554517327 |

## Changes

match_peer already checked readiness before sending or injecting input.
Its new optional stream owns a cleanup callback until leave, including
replacement or cancellation. server_data.start exposes the launched host
and create retains the earlier return type. The bot closes an unattached
stream on refusal and closes an attached peer on final disconnect.
A refused simulation step starts a 30-second allowance for collision
loading. A successful step or reconnect notification resets it. A broken
rollback or expired load fails that bot and releases its session.
A temporary break with a reconnect policy preserves the session for the
server's delta, as in NetClient.cpp. The CLI itself keeps the native
default of no automatic reconnect.

The first in-memory room on the real map failed at MatchStart with
“actor.tickRate differs from simulation tickRate”. apps/netbot/main.cpp
used the default 20 Hz on creation. The Fledge creator now derives the
room rate using headless_actor.match_tick_rate before requesting it.
The real map needs 60 Hz. Joining and queueing continue to respect the
server clock.

## Verification

The pinned interpreter passed 3/3 fixed stream tests, including the
native frame sequence, a missing-chunk timeout, and an in-memory
server that reconnects a loading peer and eventually disconnects it.
Both shutdown paths called release once. Existing netbot tests passed
4/4 fixed and 4/4 float, Server parity 4/4 fixed and server data 5/5
fixed. Float refuses lockstep. JSON validation and git diff --check
passed. No live sockets or compiled CLI run in this stage. Next verify
that a client requesting multiple matches releases its previous room.
