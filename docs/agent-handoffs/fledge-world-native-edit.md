# Object fields declared by a project module

Implementation 7cf0b1390b.

Base 32806700cc. Shared progress 31.3% switched and 57.6% written.

## Native comparison

Native.h defines LiveEditDecl and the optional read and write hooks.
Native.cpp registers fields in module order after built-ins and resolves
the module's store for every access. Simulation.cpp refuses duplicate
names, late registration, bad arity and stale entities. LiveEdit.h
specifies the player-zero command and the one or three signed words.

game/native_registry.live_field binds a writer and optional reader per
field during legacy factory setup. game/native keeps the declarations
per match. game/live_edits copies the declarations and checks for a
live module store before calling the owner. The owner must validate
before writing, just like its C++ counterpart. game/match_run uses
fields_for for both trace and command admission. Existing command
serialization, replay, history and snapshots remain authoritative.

## Checks

Pinned interpreter native_edit_test passed 3/3 fixed and 3/3 float.
The fixture registers a module through project_modules.attach_registered.
It verifies built-in collisions, invalid names, duplicate declarations,
missing readers, arity, stale generations, refused writes, detached
metadata, trace updates, agreed commands, replay checksum, rollback
and save/load. Existing native_system and native_registry fixed tests
passed 5/5 and 4/4. The comparison used source, without a C++ rebuild.

## Still open

No Ready additions. NativeSystem.h already has persistent, encoded,
scalar and configured owners in native_system.fdg and concrete project
installers. Generic command binding with typed resource write access
and the openLua extension point still need comparison on a real
project. Native.cpp and Native.h also require the full code replacement
path, including compatible declarations across versions. A file digest
or a static code target alone does not establish that equivalence.
