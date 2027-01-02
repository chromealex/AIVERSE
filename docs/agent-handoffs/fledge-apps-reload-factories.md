# Desktop hot loader with verified standalone project factories

Plan ef8c188250 on cbcbb0f370. Implementation fe2437cd75.

The native client links nemi_native_hot. apps/headless/main.cpp never loads the shared library. engine/game/native/Build.cmake attaches the static registrar to hosts linked to nemi_game and builds the hot module independently. AUTO can therefore use a verified Fledge installer even when building the client loader. Keep native selection for unknown registrations, plugins, protected content, absent loader, C-only loader requests and unverified Pulse. With no registered factory keep the absent-directory build check. With a factory require the existing build-time source guard. Shroomwars now pins all Bunker Wars inputs as well.

The compiler selection fixture passed both number modes with the client loader including Libraries, Strategy, World Processes, Shroomwars, Fog Memory and the guard targets. Kit.test_income_kit and Kit.test_planet_distribution passed, including changes retaining timestamps. Mac arm64 desktop Release built nemi_native_income_hot and the standalone C target. The configured client link contained both loader and Income, the headless link neither. The client itself was not rebuilt. Eight runs against the original 257968fad3 Income factory matched e76bcf28977906a9 at 11000 ticks, median loop 17 to 8 ms and p95 step 2 to 1 us.

Next bind Pulse to both golden source versions before admitting its loader build.
