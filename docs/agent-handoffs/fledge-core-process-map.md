# World Processes map preflight

Implementation 718b20e8fe.

Base 2b8908e34e. Measured 31.3% switched and 55.7% written.

Compared WorldProcessesMapHydration.h and WorldProcessesSuite.h. The temporary
game/process_map.fdg plan uses process_forms for document rules, preserves
placed generations, checks references before ECS writes and derives the
requested groups. Callers must supply existing ownership, install components
before edges, and handle Surface and planetary configuration separately.

process_map_test.fdg filter "world map" passed 2/2 fixed and 2/2 float
in memory. All 33 default documents, disabled and stale links, duplicate IDs,
existing owners, typed flags and the 17th granular field are covered.
Next connect installer groups and test whole matches. No native build here.
