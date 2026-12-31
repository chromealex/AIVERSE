# Native headless project selection

Implementation b26f82abd4.

Base 8fff5f1c8a, integration 31.4% switched, 58.9% written.
Use the same Fledge plan for normal play and Lua twin requests. main.cpp
loads the manifest once, preserves actor priority and avoids looking up
a project during replay. Rules and tile inputs share the composed file
reader. The native map analysis receives just the authored softlock and
players fields, matching SoftlockMap.cpp. Geometry is already in the game.

tests/tools/fledge_headless_plan.py matched ten cases on both numeric
builds against the older native hosts. Covered the default map, an override
with a missing default, rules with spaces, replay without a project, twin
priority over replay, actor priority over twins, invalid module and broken
JSON. The initial result comparator ignored sim time but missed the related
realtime factor. Both timing fields are now excluded. Exit codes, stdout
and stderr otherwise match.

The five vaults still match with and without pictures. Medians in ms on
arm64 Release over 21 repeats, before/after, fixed 18.51/18.70 without
frames and 23.45/23.60 with, float 18.54/18.44 and 23.70/23.45.
Against the older 257968fad3 binaries the gap at process launch is larger,
about 2 ms even on --help. The unmodified standalone program avoids that
startup expense. Follow up the unused Foundation load in ordinary Mac OFF.
