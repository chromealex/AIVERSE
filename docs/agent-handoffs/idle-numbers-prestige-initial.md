# idle-numbers-prestige — initial handoff

Owner: gameplay (capability I2, "Огромные числа и многослойный prestige")
Branch: feature/i2-idle-dec05
Status: in progress (roadmap gameplay/idle-numbers-prestige).

## Plan (bounded, reuse existing owners)

- I2-1: extend the existing `big-numbers` package (`libraries/include/aiverselib/strategy/BigNumber.h`)
  with `BigFloat`: signed decimal floating number, 18-digit integer mantissa, int64 exponent
  (|exponent| <= 10^15). Integer-only arithmetic (no libm), so results are bit-identical on every
  platform and safe in ECS ticks and replays. Exact conversion to and from `BigNumber`.
- I2-2: number formatting in the same header: full/grouped, suffix (K/M/B... or localized tables,
  10^3 or 10^4 steps for CJK), scientific, engineering, letters. Language presets and an override
  hook fed from the game's localization tables (the engine never includes libraries).
- I2-3: new package `prestige-layers` (`libraries/include/aiverselib/mechanics/prestige/`):
  layered prestige graph over BigFloat values; a layer's reset drops the layers it lists and keeps
  chosen layers/values (optionally after N resets). Save/load through Archive + NativeState.
  The meta research service keeps its own single-tree prestige; LiveOps gets no parallel graph.
- Exposure: native API (headers), skill updates, read-only MCP ops (`number_format`,
  `prestige_preview`) in the Studio balance panel.

Tests: NOT RUN (planning stage).
Next: implement BigFloat + formatting, then prestige package, then tests in `strategy_libraries`.
