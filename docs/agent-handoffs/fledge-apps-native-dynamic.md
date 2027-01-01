# Open native field maps

Implementation d7ae30b9c4.

Starting revision c53f619ef4. Tracker 31.3% switched, 56.0% written.
Compared engine/game/Native.cpp hash and serialize. Imported module
state can contain new scalar keys and whole arrays. game/native.fdg
opts those modules into the shared native_fields codec, verifies any
recorded config, and replaces both maps in place only after all
modules have loaded. Typed entries retain their original key checks.

tests/fledge/modules/native_dynamic_test.fdg passed 2/2 fixed and
2/2 float in the interpreter. Checked equal hash and bytes for ordinary
and legacy layouts with empty array maps, mixed entries, failure in
the second entry, map identity, removal of old keys and sensitivity to
individual array elements. Next wire snapshots and imported array ops.
