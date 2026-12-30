# Bot orders at a snapshot boundary

Implementation aa18bf31f6.

Base `734a37fd4a`. Shared progress 31.3% switched and 57.6% written.

## Native comparison

`engine/game/ComputerPlayer.cpp` uses thinkInMatch in
`engine/game/fledge/MatchSession.cpp`. It submits each built-in bot
command to Simulation before the bot update returns. Simulation::submit
assigns the execution tick and sequence, or delegates once to an
attached sink. Simulation::saveState then keeps pending and seqByPlayer
together with the world and RNG. loadState restores that queue and
truncates the executed history.

A temporary C++20 probe used the existing parallel_tick target flags and
linked libraries. It started the test's two halls at seed 7, called
ComputerPlayer(1,7).update, then took a snapshot before stepping. The
original and two restored continuations each executed one training order
(type 8, player 1, sequence 1, tick 2, one unit). The fixed checksum after
three steps was 6cc946bb438d2c5c every time. The snapshot had one
pending order at tick 2 and player one's sequence was 1.

## Changes

Before this stage the built-in controller left orders in game.sent until
the next step. A restore cleared them. Taking a shared snapshot just
before the bot update also captured the updated bot memory on the first
subsequent step. All four new tests failed before the change.

`engine/fledge/game/match_run.fdg` now runs the copy-on-write barrier
before updating a bot and submits built-in orders before returning.
Registered controllers already submit through their turn callback.
In-memory moments also clone the staged commands of low-level producers
that use the game directly. Restore clones their arguments again to
keep repeated continuations independent. The disk format stays the same
because write already submits staged commands before serialization.

## Verification

The pinned interpreter passed 4/4 in fixed and 4/4 in float in
`tests/fledge/modules/snapshot_orders_test.fdg`, including a delayed
training order, shared bot state, argument isolation and a local session
sink receiving one submission. Fixed regressions passed for registered
bots (6/6), headless copy-on-write (4/4) and restore (3/3).
The in-memory fixed match_client suite covers match_peer and passed
9/9. There is no separate match_peer_test file. No network session or
GPU device was opened. Next exercise low-level bot input on the full
peer transport with a checkpoint between decision and send.
