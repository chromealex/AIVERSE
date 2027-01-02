# Network entry points

Implementation f4f94988cc.

Base bda481feaa. Last measurement 31.3% switched, 56.0% written.

Compared apps/server/main.cpp startup, key files, control and player
ports, output, shutdown and exit codes. apps/server/fledge/main.fdg
binds the existing session and match_ports. It reads the first key
token, retains the decoded arrays until shutdown, and clears them
after closing the listeners. UDP and web use the ordinary listener
settings. The battle port honors loopback. POSIX shutdown blocks INT
and TERM and polls pending signals from the main loop. Its mask layout
assumes little-endian Linux or macOS and still needs native verification.

tools/fledge/build_battle.py can stage --app server and --app netbot
with the same locked packages and transport sources used by battle.
tests/tools/fledge_server_staging.py passed pinned check for all three.
The first check caught FDG0006 in the battle bot, fixed in 5086c0d7bd.
No native link, live socket test, custom native project or CMake switch
in this stage. Next build both commands, check signal handling with
connected bots and compare output and exit codes with the native pair.
