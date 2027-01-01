# Use Fledge headless for games with split JSON rules
Apps, claude/project-thread-85kgdi.
Implementation e437b11bf1.


Compared JsonCompose.cpp, actor_project.composed, game_data.wanted
and the native headless replay reader. AUTO now visits string and array
includes relative to each rules fragment. The existing runtime still owns
composition. Missing, repeated, parent-relative or linked inputs and
unknown extensions leave automatic selection off. The configure watcher
and build guard both use the same recursive dependency list.

CTest fledge_headless_data passed 1/1. This covers a nested script
introduced at the same timestamp and after a normal edit, invalid lists,
cycles and missing files. An initial test reused broken JSON left by a
negative test. Restored the original fixture before splitting it.

A stationary fixture matched saves but lacked the commands required by
the interop test. Instead split the installed Skirmish rules into a base
including unit types and a separate victory document. All nine dependencies
were discovered. Native and standalone macOS x86-64 fixed headless agreed
on save bytes, AI state, logs, invalid sidecars, rollback, replay and
resume for 300 ticks, 22 commands and 15 checkpoints, 3c15a646098c2951.
Next cover project-local Fledge controller registrations.
