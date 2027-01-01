# Learned routes in the standalone executable

Implementation 6e03deb764.

Based on ca7c7ddd5c. tests/tools/fledge_headless_director.py accepts
--waypoints frozen and --waypoints online. Both run the fourth actor
with the project's pinned model and leave the three planners in place.
The frozen case omits training. Neither case includes the collective
or analysis options.

The standalone fixed executable matched a native host linked to
examples/native/universal_ai/native/WaypointModule.cpp. With seed 29
through tick 600 the frozen trace ended at e519f58c3de1f8d1 and online
at c525839c620e7903. Both full logs agreed. Both hosts restored at tick
80 and ran another 40 ticks with ordinary and shared snapshots. Saves
at tick 100 including bot state matched byte for byte. Replays and saves
continued across both hosts. Model rejection is covered separately in
waypoint_module_test.fdg. Next compare the complete sample.
