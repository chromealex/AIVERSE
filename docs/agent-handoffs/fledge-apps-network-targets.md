# Optional CMake network programs

Implementation 489ccdb309.

Compared the existing native executable definitions and standalone
tools/fledge/build_battle.py. Shared the pinned compiler, replay CPU,
locked packages, generated C and codec setup in Standalone.cmake.
NEMI_FLEDGE_NETWORK opts deterministic macOS and Linux desktops into
three Fledge entry points. They include the existing socket and platform
call helpers. Headless project installers are not linked to these generic
programs. The old UnitBattle library remains a dependency of native tests
and is excluded from a standalone network build unless explicitly needed.

The small tests/tools/fledge_network_targets project configured and
generated with WITH_HEADLESS off and on for arm64. Without an explicit
architecture CMake selected x86_64 here and the Apple community spool
correctly refused it. The fixture checks the target source lists and
registration of the offline battle test. The next combined configuration,
build-rule inspection and staging tests were declined during the quiet
window after enabling --emit-c-only for networking. The new executables
have not been linked.

Next build the three targets and both headless entry points with an
explicit target architecture. Run fledge_battle_cli and the local
loopback checks before considering a default switch. Keep C++ callers
and tests available until those checks pass.
