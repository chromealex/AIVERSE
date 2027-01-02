# Test project-bound headless targets

Implementation 90cca7955a.

Mirror engine/game/native/Build.cmake directory selection in the small
fixture, honoring NEMI_NATIVE_DIR before the content directory. Reconfigured
both builds without the private _native_dir cache argument. The real
Program.cmake registers only the acceptance test of the selected project.

Deterministic macOS arm64 CTest passed 4/4 for planet-demo and 4/4
for BW. Both selections covered the AUTO reconfiguration matrix, the
default matrix, the CLI and their respective project test. The additional
AI staging and module tests were outside this filtered invocation.

The projects were selected explicitly. Automatic selection for arbitrary
native source trees still requires a complete Fledge installer and evidence
of equivalence. Next verify unsupported builds remain on the old runner.
