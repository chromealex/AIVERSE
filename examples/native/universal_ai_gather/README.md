# Universal AI — Gather Laboratory (stage 11c)

Opt-in native project with three autonomous workers (GOAP, HTN, BT), two
explicit one-unit AI slots, a shared depot, and a wall requiring a route
around it. Each worker aims for three actual deliveries of ten ore: expected
final player-2 stock is 90, with no outstanding AI tickets. These are intended
acceptance values, not measured results.

The existing GameCore vision/grid pathfinder, movement, Gather/Return,
economy and deposit event own all gameplay. The native project owns the one
ReservationBook for these two AI slots and a serialized scope of lease
references; no global harvester cap or copied stock. Current owner-authorized
observations are ranked by bounded actual path queries, then the common
planning admission grants a visit. One-shot Gather uses the existing
Order.param field; after deposit the worker must acquire a new slot. No
automatic resource retarget or repeat for this opt-in command. Return and
deposit are separate from accepted order and from hypothetical planner effects.

The demo uses fog=none for transparent competition, infinite nonblocking ore
nodes, and an exclusive scripted computer seat. If the owner denies or loses
a Gather lease, the module releases the ticket and uses the existing Stop
command for that exact active Gather only; it does not stop a human-owned
actor or cancel a Return trip. Failed Return with cargo is intentionally not
overwritten. Native setup and load validate bounded state. The rules-inline
planning document is the runtime authority; ai/gather.json is a matching
Studio inspection asset, not a hot-reload binding.

Open the project in native Studio with its C++ module built, run local Play,
select workers in Runtime Inspector, and inspect AI Graph using ai/gather.
The shipped source can also be selected with AIVERSE_CONTENT_DIR for
a project-native client/headless build. Native compilation, real gameplay,
screenshots, COW/save/replay and platform acceptance remain NOT RUN.
