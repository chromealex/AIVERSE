# Universal Darwin project source kits

Base fe967c94bf plus registration 5173d97999, catalog selection
dd6b681046 and source kit support 018218ff7c. Implementation and
tests 97a096eacb. Last coordinated progress.py reading 31.4% switched
and 59.1% written.

apps/headless/fledge/UniversalKit.cmake uses nemi_headless_catalog_pin
on both architecture manifests before running nemi_headless_default.
Both digests must match. A nonempty digest must select the same
NEMI_HEADLESS_CATALOG property on the project. The configuration,
incremental and CTest commands then verify both original manifest pins
with --catalog-project. The existing per-slice source and shared runtime
verification remains in force. Community and planet pairs do not accept
project catalogs. An explicit single kit still cannot imply a second
trusted architecture.

## Checks

Ran the two macOS Kit tests in tests/tools/fledge_headless_kit.py with
temporary output on the designated build volume. The producer uses the
existing compiler double with a simulated successful catalog interpreter.
Catalog hashing, headless_kit.py create and verify, CMake selection and
offline guards use the production implementations.

* test_universal_catalog passed in 8.369 s. A path containing spaces
  worked after removing compiler access. Changing the Lua script without
  changing its timestamp failed the incremental target and configuration.
  Re-pinning either manifest with a different or absent digest also failed
  selection. Restoring both original kits passed.
* test_universal_distribution passed in 38.963 s. The generic fixture
  builds a tiny C binary and checks arm64 and x86_64 with lipo. It covers
  changed pins, runtime mismatch and explicit single-kit refusal.

The combined command passed 2/2 on the integrated inputs in 45.677 s.
This does not measure a full game or use the real Fledge compiler to
produce a project kit. The next integration check is a paired release
build with an actual supported Lua project. No current source was retired.
