# Project AI installers in standalone headless

Implementation 70dc5bf8e6.

Built on c45a859c28 and c199367e22. match_setup passes the authored
entities to project_modules. NativeSystem.h installer projects two empty
maps and its registered ECS schemas hold the persistent state. Both
installers use that representation and the same project rollback path.

Tested tests/tools/fledge_headless_director.py with the standalone binary
and a native nemi_headless linked with DirectorModule.cpp. Repeated with
--waypoints and a native host linked with WaypointModule.cpp. The latter
uses the three planner actors only. Learned, online, decision analysis
and collective channels were excluded and are rejected by this revision.

The full logs agreed through 600 ticks. Last sums were 3999bea5887467eb
for Director, 46c4cb3a532162dd for waypoint planners. Both hosts wrote
identical saves and AI sidecars at second five. Both replay and save
continued across hosts. Both ordinary snapshots and copy on first write
passed restore verification. The existing CLI smoke passed as well.

Next check additional waypoint channels separately. No changes to the
native factories or to generated game sources.
