# Linked module presentation and state adoption

Implementation 925cd2ec19.

Base cd4d6ac043. At the last progress measurement 31.3% switched,
57.7% written.

Native.cpp selects an entire instance in relink. Native.h infers
the scene bit in bind, while snapshot, inspection and writeback can
be absent independently. NativeLua.cpp copies the base instance
and replaces only the simulation handlers. Native.cpp probes the
static adopter on a copy before accepting a twin, and commits an
adoption only for a live code change.

In engine/fledge/game, project_modules now infers the legacy scene
bit. native_code keeps all four projections on each linked version
and rebinds them on install, clearing missing callbacks. native_views
provides scene_bodies for the match's own registry. native and
twin_hook retain the initial adopter for returning to static and
for twin probes, including modTwin. Offers still select only code
already linked by the trusted project.

tests/fledge/modules/native_relink_test.fdg reproduces x=3 and 5
from NativeBodies in tests/game/scene_history.cpp, then switches
to a different producer and a version with no inspection or client
view. It checks append semantics, unchanged checksums on reads,
rejected scene removal, shared rollback, save/load, returning to
static, Lua inheritance and refusal without state mutation. Pinned
interpreter results were 2/2 fixed and 2/2 float. Additional fixed
checks passed native code 3/3, views 4/4, installer 1/1, dispatch
3/3 and probe 6/6. No build or native run.

Native.cpp and Native.h remain open for generic live configuration
registration and version-dependent restore checks. The existing
Pulse project supplies its own configuration owner and save validator.
