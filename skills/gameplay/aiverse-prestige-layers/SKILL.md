---
name: aiverse-prestige-layers
description: Add layered prestige (prestige, ascension, transcendence) to any native AIVERSE game with BigFloat currencies, root or log10 gain, resets that keep chosen layers and values, and NativeState save/load. Use meta research prestige for server-side tech-tree resets.
---

# Prestige layers

Read `libraries/include/aiverselib/mechanics/prestige/PrestigeLayers.h`, then
`PrestigeData.h` (JSON) and `Persistence.h` (save). Numbers are `BigFloat`
(`skills/core/aiverse-big-numbers`).

1. Describe layers in the module config (order matters; layer 0 is the run):
   ```json
   {"layers": [
     {"id": "run"},
     {"id": "prestige", "currency": "stars", "source": "run.cash", "threshold": "1e6",
      "gain": "root", "root": 2, "resets": ["run"],
      "keep": [{"layer": "run", "value": "autobuy", "after": 2}]},
     {"id": "ascension", "currency": "souls", "source": "prestige.stars", "threshold": 100,
      "gain": "log10", "scale": 2, "resets": ["run", "prestige"],
      "keep": [{"layer": "prestige", "value": "@resets"}]}]}
   ```
   `prestigeFromJson` validates: unique ids, sources and resets only on lower layers,
   positive threshold/scale, root 1..64, keep only on reset layers. Unknown fields fail.
2. Gain: `floor(scale * (source/threshold)^(1/root))` or
   `floor(scale * (log10(source/threshold) + 1))`; nothing below the threshold.
3. `prestige(state, id)` is atomic: it drops every listed layer except keep rules
   (`"*"` whole layer, `"@resets"` its counter, or a value name; `after` = only once this
   layer's counter reaches N), adds the gain and increments the counter. Show
   `pending(state, id)` in UI before the player confirms.
4. Income goes through `add`/`set` (values never negative). Keep the state in NativeState
   with `storePrestige`/`restorePrestige`; bump the revision when definitions change.
5. Commands come through `Simulation::submit`; validate the player before calling prestige.

Preview definitions headlessly with MCP `prestige_preview` (Studio Balance panel): it
validates the JSON, shows pending gains and the state after a prestige without saving.
Tests: `prestige_layers` (`tests/libraries/prestige_tests.cpp`).

Build: `AIVERSE::lib_prestige_layers` (depends on `big-numbers` and `aiverse_engine`);
native OBJECT modules call `aiverse_native_use_libraries(target prestige-layers)`.
