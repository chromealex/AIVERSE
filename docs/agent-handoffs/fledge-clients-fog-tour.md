# Fog memory tour

Implementation a741b29e51.

Base `41c8f488f6`. The last integration measurement with
`python3 tools/fledge/progress.py` was 31.3% switched and 55.7% written.

Compared `demos/fog-memory/native/FogTour.cpp` with
`engine/fledge/game/fog_tour.fdg`. The demo ID is `fogtour`. The six
configuration fields stay fixed on restore. Step accepts 0 through 4,
towerGen accepts the unsigned 32-bit range and towerIndex additionally
accepts -1. Both -1 and UINT32_MAX mean no target when issuing orders.

The scout receives orders at the start and at second 7. At second 13,
the tour records the enemy tower handle and calls the combat damage
owner. From second 17 the two attacks wait until four grunts are
available. The module passes the original handle to
`game_core.apply_command` even after death. The general
`gameplay_actions.order_units` helper would discard this handle.
The demo has no separate visibility model.

`tests/fledge/modules/fog_tour_test.fdg` uses the shipped rules and Valley
map. To keep the check small it places the scout at the two ordered
destinations and runs vision there. It samples tick boundaries at 20 Hz,
removes the tower through combat, checks the wait for a fourth grunt and
inspects all four remembered attacks. It also checks the messages and
save-field bounds.

The initial isolated Valley check passed. The first run via the normal
registry returned "not compiled into this build" because the installation
branch had been added without updating the admission list. The separate
missing-type test passed and matched the native tower diagnostic.

After the integration owner corrected admission, the pinned
`fledge check` passed. `fledge test --interpret --filter "fog tour "`
passed both tests in fixed mode and both tests with `--feature float`
(247 filtered in each run). The Valley check uses the registered
`native.fogtour` system and its restore callback.

Next run the normal module suite and compare complete uninterrupted
matches with the native demo on Valley and Hills after the build pause.
The focused test does not check pathfinding over the full journey.
