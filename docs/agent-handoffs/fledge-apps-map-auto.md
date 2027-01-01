# Select registered map scripts for standalone headless
Apps, claude/project-thread-85kgdi.
Implementation b9585109fc.


Compared Script.cpp scriptFiles with battle_project.script_files.
An explicit project-relative rules map may now select a Fledge project
registration in AUTO when the map is listed and all selectable maps
produce the same ordered names after deduplication. Use the same options
during configuration and during the build-time project check. Unbound
scripts and differing map registrations still need a separate port.

The headless_data configuration suite passed for map-only scripts, a
repeated entry, an unlisted map, reversed order and a map with no binding.
Moved the last Lua lab entry to the map after a repeated rules entry.
Both the built-in and the separately configured x86-64 AUTO target
with NEMI_FLEDGE_RULES_MAP matched native C++ at ten checkpoints, tick
200, 26 commands, d26e09df573458e6. Each loaded the other's replay
and save. Reordered scripts and changed imported libraries failed
as expected. Next cover distinct registrations per map.
