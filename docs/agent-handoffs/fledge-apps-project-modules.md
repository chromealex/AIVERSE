# Standalone project systems in headless

Implementation 10b34c2d49.

Built on a333625af4 and b6b38502de. game/project_modules.fdg installs in
rules order. game/native.fdg follows Native.cpp and NativeSystem.h for
identity, sorted fields, digests and archives. The no-module format stays
empty. Match snapshots restore the same tables held by system callbacks.
The native host retains its own registration.

Fixed and float project_modules_test each passed 203 checks including imports.
They cover rollback, truncated payload, immutable settings, invalid id, config
and command numbers. The standalone CLI smoke and replay passed.

Ran tests/tools/fledge_headless_modules.py with a standalone fixed runner and
a native nemi_headless linked with the eight RTS GameRules.cpp factories.
All eight full checkpoint logs, tick 200, last tick and winner matched.
All sixteen cross-loads from second five matched at second ten.
The agent also checked five single resource cases plus a mixed case, paired
saves and AI sidecars, twelve cross-loads and six errors against C++.

These nine IDs have static implementations. Unknown factories and Lua mod
replacements are refused. Custom project builds, hot reload and native Lua
twin comparisons still need the old runtime. Keep the sample factories until
the remaining project hosts switch. Next cover other project modules.
