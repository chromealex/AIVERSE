# Station relocation at a planet cell boundary

Implementation 43a889ead1.

Base ab6f77e7d3. Last measurement 31.3% switched and 56.0% written.

The float correction in engine/game/Planets.cpp depends on the active
simulation mode. After b951247526 it also runs in Fledge float mode.
tests/fledge/modules/planet_border_test.fdg isolates the station check
in tests/world_processes_gamecore_native_test.cpp around line 1952.
It uses the same face and coordinates, with uniform terrain elevation
instead of the native soil footprint, and checks both the mode and
retention of the old cell and bucket after movement.

Passed 1/1 interpreter test in fixed and 1/1 in float. This test does
not require a particular number of angular adjustment iterations. Next
check the complete native terrain fixtures in the compiled runner.
