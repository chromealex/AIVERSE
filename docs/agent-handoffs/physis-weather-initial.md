# physis-weather: handoff, 2026-12-23

Owner: PHYSIS. Branch `claude/project-thread-adi59n`, from `origin/5.2.0` at 96587f8a5, later merged with aba3bbed9. Implementation: a7f2741a5.

## What and why

Owner's request: the weather made for the planets of AIVERSE GENESIS belongs into PHYSIS. This stage moves the
numbers: air of a body, falling speed, visibility, fog, dust, thunderstorms, lightning of three kinds, thunder, the
measured wind of a hurricane. See `docs/physis.md`, "Weather and lightning".

- New: `PhysisWeather.h`, `PhysisLightning.h`, `PhysisWeatherAssets.h`, test `physis_weather`.
- `PhysisStorm.h`: new kind `MeasuredHurricane` (value 2). `Hurricane` and `Tornado` give the numbers they gave.
- `PhysisIntegration.h`: `enableWeather`, system `physis.lightning`, three schemas, registered only with the option.
- Map block `physis.weather`; the same parser backs runtime, MCP and Studio authoring.

Compatibility: maps without the block and hosts without the option keep save manifest, systems and checksums.

## Checked

GCC on Linux, deterministic and float numeric modes: `physis_weather` and the neighbouring PHYSIS tests, see the reports
named in the manifest. `check_layers.py`, `check_contracts.py`, `catalog.py check`: pass.

## Not run

Mac quick, Windows, web, phones. Studio and MCP binaries: the added check in `physis_authoring_test.cpp` and the two
panel edits are source only. No budgeted performance run.

## Open, in this order

1. Drawing in the engine: volumetric funnel, hurricane of clouds, bolts, rain and snow. GENESIS has them for WebGL2 only
   (`examples/world` of the SDK); the engine needs Metal and Vulkan as well.
2. Thunder and rain as cues of `PhysisNatureRuntime`.
3. Damage of strokes through `GameModule::environmentDamage`.
4. A form for weather banks in Studio.
