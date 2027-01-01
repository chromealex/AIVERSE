# Script output in the standalone headless entry point
Apps, claude/project-thread-85kgdi.
Implementation c29d463927.


Compared apps/headless/main.cpp attachScriptLog in normal setup and
the fresh verification simulation. A native Lua print on load and every
half second gave "[script] setup" and "[script t=10] step" over twenty
ticks. Quiet suppressed both. Invalid fractional Lua literals still
printed a setup error in both modes. The Fledge host now collects startup
and live messages in the reply, including errors under --quiet. Output
remains buffered until the CLI returns. Rule code runs via compiled
bindings and the existing importers.

The Fledge test using a real match matched both lines in fixed and float
and checked duplicate error suppression. Two focused checks per mode.
module_tests.py passed headless_script_log, headless_restore, headless_cli
and headless_playtest. Rebuilt root AUTO and passed 12/12 headless CTests
and the native Income comparison.

Checked the option names of the native entry and headless_options, 49/49.
The CLI work from fledge-apps-headless-modes, map hosts, bench, restore,
twin comparison and script output now covers the entry point itself.
Count main.cpp as written only. Do not remove its compatibility build
until arbitrary Lua, project-native factories, protected content and
packaging without a development compiler have replacement paths.
Open checks at 31c36ede68 include parallel path accounting in shared
matches and two GPU ORCA tests. The 12 local tests do not cover those.
