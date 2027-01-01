# Shared match events and results

Implementation ec881180e8.

Branch `codex/nemi-dec29-port`, starting revision `dd3c5c28ac`.
Last tracker 31.3% switched and 56.0% written.

Compared `eventsStayApart` and `result` in `tests/shared_match_test.cpp`
with `actor_host.event_type`, `game_core.current_result` and
`game_core.freeze_outcome`. The new test uses the same seed, tick rate,
input sequence, weapon intervals, firing direction and six-unit separation
on a compact grid with one hall per team. It retains triggerlab's
noStructures victory and lost trigger.

The host shot and character death have their own event range. Exactly
one grid unit death reaches the trigger, increasing dead by one.
Elimination freezes team 1 with a populated outcome blob while grid
live_result is still zero. Surrender in deathmatch freezes team 2.

The pinned interpreter passed 3/3 fixed and 3/3 float. No implementation
difference surfaced in these cases. No native binary or full suite ran.
Next include the new module alongside the shared actor and combat tests
in the full gate.
