# Connect the local city view to the remote bot loop

Implementation ea9beb7149.

Baseline 7c29e615b6. Use game/city_mirror.bot_view for the optional Host.mirror in
game/city_bots. The local SimConfig uses seed 1 even when bot input uses seed 17.
Release the command sink after producing the final report.

Ran python3 tests/tools/fledge_city_bots.py BUILD --mirror --release against both arm64
Release references. The extracted apps/city/main.cpp runBots and Fledge produced identical
342 outgoing packets, 18 network summaries, 18 mirror reports and exit status in each mode.
The fixture uses controlled time and loopback transport with one silent peer for four players.
Median ms for 1, 4 and 12 players after warmup were C++ 0.440/0.527/0.760 vs Fledge
0.178/0.254/0.451 fixed and 1.447/1.559/1.165 vs 0.158/0.231/0.424 float.
Concurrent compilation adds noise to these short timings. This is a local protocol check.
Keep the native entry until real UDP, serving and process options are covered.
