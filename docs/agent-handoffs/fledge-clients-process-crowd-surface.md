# Planetary CROWD reservation and gravity support

Implementation 96580982b7.

Base `46865eb98c` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.8% written.

Compared the library's `CrowdGameCoreSurface.h`, `CrowdSurfaceSlots.h`
and `SurfaceGravitySupport.h` with `game/process_crowd_surface.fdg`.
`process_crowd.bind` hydrates the common components. The planet
installer saves only agents, slots and preferences and schedules one
`crowd.surface_slots` callback. The flat installer retains the route
schema, cursor step and local avoidance. Assignment of a flat route
to a planetary runtime fails.

The planner orders valid owners by packed entity, groups places by
the canonical Surface body and asks `crowd_ways.places` for reservations.
It rejects mixed sampled ticks and rechecks every agent before commit.
GameCore checks the unit layer, mobility and slot passability. Optional
gravity support uses the canonical face normal and altitude above
terrain, `process_gravity.at` and `planet_sites.hold`. Idle units farther
than 0.7 from the target receive a queued Move via `game_core.issue`.
The previous allocation gates repeated requests to the entity's turn
every 16 ticks. Transforms, combat targets and actual paths stay with
their existing owners.

Pinned `fledge check` passed. Interpreter checks passed in fixed and
float modes, one filter at a time.

- `tests/fledge/modules/process_crowd_surface_test.fdg`, filter
  `process crowd surface`, 3/3 each (255 filtered). Reproduced the native
  `checkPlanetCrowdSlots` seam, remote body, blocked and excluded cases.
  Also checked mixed ticks, stale commit, support classifications and
  GameCore orders with PHYSIS attraction, repulsion, hold, combat,
  existing movement, an occupied queue, retry cadence and arrival.
- `tests/fledge/modules/process_crowd_test.fdg`, filter `process crowd`,
  5/5 each (162 filtered), including flat route save/restore.

The native comparison used source only. No builds or complete demo
simulation. Next compare the combined planet demo and native host,
including COW rollback and retries after a blocked path.
