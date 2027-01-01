# Independent community source kit

Implementation 9889542871.

Use headless_kit.py create and verify with --app community. The manifest
identifies the community entry point. The producer passes no project
registration, AI override or script binding to the host. Set
NEMI_FLEDGE_COMMUNITY_KIT to this trusted local kit. Existing compiler
selection takes priority. The kit can supply Gather even when the game
still needs C++. Both opt-outs, hot reload and protected content retain
their previous behavior. Linux still requires explicit host opt-in.

Compared CommunityLlmHost.cpp and the GatherModule.cpp registrar from
257968fad3 against the Fledge Gather executable. The native Release arm64
build warned about common alignment. The new root target linked six C
objects without the C++ host, GatherModule.cpp or nemi_game. All seven kit
unit tests passed. The AUTO fixture used one cache for 13 configurations,
including a community kit presented to the game selector and rejections
for architecture, numeric mode, protection, reload and explicit opt-outs.

tests/tools/fledge_community_host.py passed against both deterministic
executables. It checks matching recording payloads, cross-playback, local
job expiry, corrupted checkpoints and refusal of invalid inputs without
a provider. For speed, recorded 2400 ticks once with the C++ host at seed
29 and both reply intervals set to 2. After one warmup, 12 alternating
pairs of --replay including process startup and file I/O had median wall
times of 48.380 ms native and 28.904 ms Fledge. Every replay succeeded.
Live waiting time for external inference was excluded.

No Linux or float kit run here. Progress before landing was 31.3% switched
and 58.4% written. The old host remains needed without a kit or compiler.
Next, cover the combined game and community configuration in release packaging.

## Combined target check

Recreated both kits after integrating the actor, pack construction and
iterator changes. At 40e388de7e, root Release arm64 built both targets in
one CMake tree without a compiler checkout. Both link lists used C sources.
Three lua_lab cross-runtime checks and the community recording and playback
suite passed. With the same 12-pair workloads, lua_lab measured 253 versus
109.5 ms, checksum f781ce242b866112 and p95 440 versus 274.5 us. Gather
replay measured 48.829 versus 29.183 ms. The later open pack publication
stage changes source inputs and requires new kits for future builds.
