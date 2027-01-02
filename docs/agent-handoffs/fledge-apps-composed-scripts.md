# Use nested script registrations in standalone builds
Apps, claude/project-thread-85kgdi.

Implementation 5dbf0d998a.

Compared Script.cpp scriptFiles, JsonCompose.cpp and game_data._add.
Collect the parent before the children and keep the first occurrence
of each script across the result and the optional map. Use the same
traversal for AUTO and staging. CMake watches every participating rules
file. Cycles, unsupported paths and missing sources are rejected.

All eight map staging tests passed. The project AUTO selection and
reconfiguration test passed with entries supplied only by an included
document. Split Lua lab into three fragments with one repeated entry.
Both the built-in registration and a freshly built deterministic x86-64
AUTO executable with the explicit project module matched C++ at all ten
checkpoints and tick 200 (26 commands, d26e09df573458e6). Replay and
save loading worked in both directions. Changed libraries and reordered
entries were rejected. The supplied module still has to implement the
declared scripts. Next verify scripts supplied by a map.
