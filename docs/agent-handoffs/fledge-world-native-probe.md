# Open legacy state and project rule libraries

Implementation 08687676c9.

Follows fledge-world-native-code. Shared progress 31.3% switched and
57.7% written.

## Native comparison

Native.cpp serializes both maps for a legacy module. The previous
non-overlay read assumed the initial key count and zero vectors.
game/native_registry.legacy explicitly selects the open NativeState
format in game/native. Its ordered tick and direct commands share
the same two maps across rollback and disk reads. Strict projections
of existing projects retain their checks. game/project_modules copies
the detached configuration, flushes deferred ECS operations after each
installer and infers the command filter bit before linking overlays.
The code key and current twin errors are available as detached queries.

Native.cpp openNativeLua and ScriptEngine.cpp open the libraries of
listed factories before running user scripts. native_registry.rule_binding
exposes this lifecycle to compiled rules. The project supplies typed
openers and a fresh helper table for each match, independent of world
setup. The existing headless_rules host still checks source hashes.
The NativeLuaProbe fixture uses the exact test.lua source digest from
tests/tests_script_commands.cpp and the Fledge port of twice. No VM or
untrusted source execution was added.

## Checks

The initial NativeProbe fixture incorrectly expected every(1) to run
at tick zero. ScriptEngine.cpp and rule_scripts both require tick > 0.
With that corrected the original restore failed twice, including two
independent modules, and a deferred entity survived into a second
installer. The final pinned interpreter passed native_probe_test 6/6 in
fixed and 6/6 in float. It uses a compact two-seat map and the original
four commands, 30 ticks, replay, COW rollback, disk reload and another
25 checksums. Negative cases cover version, config, missing module,
truncation, library visibility and invalid helper arguments. It also
checks declaration order, isolated globals, filters and active twin errors.

Comparison was by source, with no C++ build. No Ready additions.
Native.cpp and Native.h still have independent scene producers and
version switching to reconcile. Check the mixed typed writer and
legacy reader and their declared resource access for NativeSystem.h.
