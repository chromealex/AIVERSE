# Workshop time actions

Implementation 6fcf857431.

Base `c6da281444`. Progress at handoff is 31.3% switched and 55.6% written.

## Scope

`engine/fledge/game/workshop_time.fdg` ports the four placements and eight
commands of `libraries/include/nemilib/mechanics/project/TimeBindings.h`
and `TimeActions.h`. The project installer passes the live entities and
normalized settings from `workshop_fields` once. The passive map registers
up to eight component schemas. Enabling commands adds up to five more.
The command cursor, project admission and initial map decoding stay with
the common Workshop installer.

- Chronos checks the live seat and source, records accepted moves and idle
  ticks with `chronos`, and plays independent copies through `locomotion`.
  Only the original unit receives a GameCore move order. A double has no
  inventory, unit or ownership component.
- Palimpsest uses `broken_buildings` for the one-piece stand and debris,
  and `rewind` for the sparse samples, live window and restoration checks.
- Parallax runs `parallax.review` against the two pads with
  `world_solids.against_box` and the strict overlap rule from WorldCollision.
  Fold runs `portals.way` and `portals.pass` against the live grid before
  committing the movement, facing, orders and budget.

This adapter serves one Workshop installer per match. The registry has no
typed lookup for another installer that has already claimed `chronos.clip`.
A future composed host must pass the same typed owner before enabling two
installers together. The local pads and repair socket are rebuilt per
action. No external collider generation or host address enters a save.

## Verification

The first check caught a structure passed to the array copy operation.
Damage now stages its own piece before applying the existing building step.
A direct test symlink initially lacked `workshop_chunks`. The final checks
used a temporary alias of that shared helper and the package root.

`tests/fledge/modules/workshop_time_test.fdg` passed `fledge check` and
`fledge test --filter "workshop time"` in fixed and float modes. Each run
passed 3 tests and skipped 247 unrelated tests. The tests read and write
all thirteen schemas byte for byte from the six C++ saves at ticks 8, 13
and 31 under `tests/libraries/fixtures/mechanics520` (revision
`3c3272df40`). The active source and actor have 15 and 14 frames at tick
31. The actor has consumed one frame. The claim is for tick 17, the fold
budget for tick 22. Additional cases exercise expiry, save restoration,
portal admission, scaling, idle recording and loss of source authorization.

The integrating agent also verified the fresh 27-command run in
`workshop_module_test.fdg` against all six complete C++ saves. Every byte
matched. No C++ rebuild was run in this stage. Next run the complete
module suite and the headless project comparison at integration.
