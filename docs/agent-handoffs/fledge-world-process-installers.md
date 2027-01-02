# World Processes suite installers

Based on 595c9c81b0 in codex/nemi-strategy-auto. Registration beee20e5b9,
implementation 691361b33b. Last shared reading 31.4% switched and 59.8% written.

## Native boundary

WorldProcessesSuite.h is ready for its callers. game/process_map.suite_flags
parses the ten booleans and implied categories. game/process_suite.enabled,
install and install_with cover SuiteFlags.any and both installSuite overloads.
Pass the complete dictionary from suite_flags to install_with or hydrate.
GameCore now selects the same API through game/process_module.hydrate.
The host can supply gravity, crowd, trails, granular and area owners. The
existing ECS systems retain diffusion, device stages, climate and succession.
There is one world. No new ticks, persisted fields or alternate solvers.

game/process_suite.hydrate checks the spatial owners in native order.
Missing map entities and an empty array have distinct MORPH diagnostics.
AETHER belongs to the map path. The default flat GRANULAR installer works
without an active GameCore surface. EVOLVE registers its area owner before
placement. It keeps the position of the row with EvolveArea when a later
row references the same entity. In both languages the example at
(-0.125,7,0.125) gives (-13,13) centimetres despite a later alias at (5,8).

Keep WorldProcessesMapHydration.h outside Ready. Standalone installation
owns the schemas it creates. process_map.prepare can check pre-existing
host ownership, but custom hydration into another host's already populated
pools still requires those typed pools from the owner. Never install a
parallel component column to bypass this. No forest or bank changes.

## Checks

Compile tests/fledge/compare/old_sums/process_installers.cpp as C++20 with
-arch x86_64 -ffp-contract=off -I. -Ilibraries/include -Wl,-dead_strip
and -DNEMI_NUMERIC_FLOAT=0 or 1. Link the matching existing engine and
Fledge static libraries. Both runs checked six refusals and the aliased
area. The printed sequences matched process_installers_test.fdg, with 14
ordinary systems or 13 entries including five custom installer markers.

Use the combined procedure in fledge-world-process-hydration.md, now 51
imports including process_installers_test. The pinned Fledge JIT passed
542/542 fixed and 542/542 float with CPATH set to the repository root.
This includes the earlier linked IMPRINT example, archive and replay
checks. Initial compilation rejected an optional error return, direct
Entity equality and a block lambda. The committed code uses a typed
runtime result, pools.of_world and a named callback.

## Measurements

Time 100 fresh registrations of the ordinary seven-group JSON from the
fixture. The x86_64 C++ probe at -O2 gave medians of 7.955 ms fixed and
7.847 ms float over five runs. At -O0 one run took 15.953 and 15.837 ms.
The native-arm JIT using run.new_run, suite.install and a check for 14
systems took 1.190 and 1.164 ms over five batches of 100, measured with
time.monotonic. Different architectures and runtime setup costs prevent
a direct speed comparison.

For a paired JIT check, import game/process_module from 595c9c81b0 under
a second name alongside the current module, sharing all other owners.
Use the same prepared empty grid state, fresh runs, an empty entity
array and the ordinary seven-group config. Five 100-setup batches gave
medians 1.645 to 1.661 ms fixed and 1.493 to 1.420 ms float. The setup
difference in fixed is within batch variation. No claim of a tick speed
change or broad native build.
