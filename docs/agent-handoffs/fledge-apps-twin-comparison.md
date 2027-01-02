# Headless comparison of imported game ticks

Implementation 2aee769d32.

Base b57bf32f5f. Progress 31.3% switched and 56.0% written.

Compared apps/headless/main.cpp luaTwinParity and engine/livepatch/LuaTwinParity.h.
The right match replaces a single named native tick for each loaded
module with an available and accepted source. Both matches use the same
driver. Missing modules keep their compiled implementation. The CLI
requires at least one twin, a nonzero tick count, no divergence and no
runtime errors. The stricter flag also requires no missing modules.
Full paths are sorted to resolve duplicate file names like the native walk.

tests/fledge/modules/headless_twins_test.fdg passed 8/8 in both number
modes. The real Income source matched for 41 ticks. Adding one raw unit
diverged on the first tick. Changing a module field reported its key.
An error on the second tick failed even with equal checksums. Earlier
test setup with a lone player failed to exercise payments. The fixture
now uses two seats and survival victory. headless_rules_test passed 2/2
in each mode, including malformed first file and a missing second module.

The report retains the historical cpp and lua field names. They mean
the compiled Fledge port and the imported source respectively. This
does not compare arbitrary C++ factories or run a complete Lua VM.
Custom projects still need their existing native build. Next run both
versions of Pulse through the actual command dispatcher.
