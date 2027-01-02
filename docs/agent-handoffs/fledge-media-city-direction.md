# Continuous city stick input, tick 43

Base `785ea6cf85`, implementation `baa559a3f6`. Latest integrated progress.py reading was 31.4% switched and 58.8% written.

## Cause

At tick 43 the stick is (43 × 1711) modulo 65536, or 8037. The earlier [broadcast probe](fledge-media-city-broadcast.md) found the facing X double at bits 4604448924563846685 in Fledge and 4604448924563846684 in the optimized native build. The velocity and one checksum per seat policy changed. Packet quantization hid the difference.

`engine/game/DirectControlInput.cpp` uses both fxSinTurns and fxCosTurns of one masked Q16 turn. Native Clang can pair the calls. Fledge was reaching sin and cos through two different Num and Real functions. In pinned Fledge 7e23e18aa9, spec/modules/math.md specifies paired evaluation of math.sin(x) and math.cos(x) in one function with a shared x. src/modules.rs runs the pairing pass before backend selection, and src/inline.rs matches expressions in the original function before inlining.

`engine/fledge/game/direct_control_input.fdg` now evaluates the two public math calls from one radian value in float mode. Two times math.PI rounds to the same binary64 value as detail::kTurn in FixedMath.h. This is local to direct_control_direction, shared by direct-control movement, facing, aim, squad movement, path probes, abilities and arsenal. Other users of Num/Real sine and cosine retain their prior behavior. The fixed path is unchanged. No city mode, private API, compiler patch, tolerance, or change to tests/tools/fledge_city_server.py.

## Checks on Darwin arm64

* An independent C++20 probe called the original game::directControlDirection from perf-arm-reference and perf-arm-float-old for every angle from 0 to 65535. Feeding x.bits() and z.bits() to Hasher::u64 in order gave signed digests -826035785319246087 fixed and -3029489575619376748 float. Native tick 43 X and Z bits were 4604448924563846684 and 4604638211403121582. The new tests/fledge/modules/direct_control_direction_test.fdg checks the wrapped input, these bits and both digests. Native float constants are scoped to Darwin arm64.
* Staged the new test alongside city_broadcast, city_server, battle_mobile and battle_project with the pinned compiler. JIT passed 19/19 fixed and 19/19 float.
* Ran python3 -B tests/tools/fledge_city_server.py on the original float build with --continuous --release and again with --continuous for JIT. Each matched 443/443 rows across both policies through tick 80, including packet bytes, statistics, client state and checksums. The deterministic reference passed --continuous JIT 443/443 too. The Release client snapshot median was 1.41 microseconds versus 1.49 in C++ over seven rounds of 2048 snapshots of 250 entities. This times client snapshots only.

Parent integration should refresh affected generated units and run the merged suite. No release package, non-Darwin comparison or x86_64 oracle in this stage.
