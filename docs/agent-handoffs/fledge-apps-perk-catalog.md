# Standalone Perk Arena and combined engine checks

Plan ec7b30dac3, implementation b94d9e54df, integrating 6444d3bd32, 89c85b9a59, 74aec41488 and 0cbfadb123. Both script catalogs now track a shared list of VM sources including the progression hooks, hero functions and stat names.

On Mac arm64 Release, tests/tools/fledge_headless_raid.py with --benchmark against the original 257968fad3 binaries matched nested veto, Perk Arena, Raid receipts and Extraction in both modes. The older mixed executable had failed the nested call. Matched 686a9d218bb2e3d9 and a13f698bf86d98d4 with the new standalone executable. Median of eight paired loops on the renamed Perk Arena was 24 to 21 ms fixed and 23 to 21 ms float. The p95 step was 37 to 29 us and 36 to 28 us. Extraction remained 9 to 5 ms, p95 11 to 6 us. Both comparisons use seed 7 and 120 seconds.

After the roster change fps_survival seed 7 over 3600 ticks matched 5985314201496351292 fixed and 13693109927655136604 float. Eight alternating pairs after two warmup pairs measured median simulation 1966 to 1355 ms and 2102 to 1431 ms. The actor runner prints the simulation duration directly.

All 108 desktop template rows matched. The seven merged module suites passed 394 checks per mode. Float script hooks passed. The desktop CTests first passed 31/32. The catalog rejection test was stale, see fledge-apps-ordered-hooks.md. The six historical float VehicleControllers checks in fledge-world-match-traffic.md remain unresolved and outside the switched scope. Next compare other project API calls and static catalog rejections against the live VM.
