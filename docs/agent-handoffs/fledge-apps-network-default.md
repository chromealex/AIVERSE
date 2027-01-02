# Select the standalone Skirmish server and network bot
Apps, claude/project-thread-85kgdi.
Implementation d15957b176.


Compared apps/server/main.cpp and apps/netbot/main.cpp with their Fledge
entry points. AUTO reuses the battle desktop and compiler checks for the
standard Skirmish folder. Custom registries, rules, native projects and
protected builds stay out of automatic selection. Cached OFF remains OFF.
Explicit ON still takes the existing standalone route with an explicit
compiler checkout. Its configure test initially omitted that input and
failed. With the checkout supplied, CTest fledge_battle_auto passed,
including repeated changes of options in a single build directory.

Built the two native references including nemi_net_game and reconfigured
a deterministic macOS x86-64 build from a fresh selection. Checked both
link commands for generated C. Built nemi_server and nemi_netbot.
CTest fledge_server_netbot passed in 7.90 seconds. Direct runs against
the native references passed all four combinations. Each run checks a
UDP creator, WebSocket joiner, both slots, winner, no desync and SIGTERM.
Two first starts against the previous fixture timed out awaiting logs.
That fixture passed 4/4 on retry. Runs against the new executables passed
4/4 without retries. The room uses a small data-only survival game.

Full shared-map host selection for the arbiter and peer, other platforms,
external hosting and arbitrary native extensions still need independent
checks. Retain native builds. Next verify project-relative assets in
the shared simulation.
