---
name: nemi-big-numbers
description: Use exact big integers (BigNumber), deterministic fractional numbers far beyond int64 (BigFloat) and localized UI number formatting (K/M/B suffixes, scientific, engineering, letters) in native Nemi incremental economies. Not for signed physics or the existing meta wallet.
---

# Huge numbers and number formatting

Read `engine/fledge/BigNumber.h` and `docs/strategy-libraries.md`. The code is the Fledge package `bignum`: Fledge
code uses that directly, C++ includes `nemilib/strategy/BigNumber.h`. Use these types only for an explicitly owned custom
economy. Do not replace Fixed simulation geometry or fork the meta wallet.

## BigNumber: exact integers

- Input/output is decimal integer text; scientific notation, fractions and negative
  values are rejected. `decimal()` emits a canonical representation.
- At most 456 base-10^9 limbs (4104 digits). `plus`, `minus`, `times`, `dividedBy` (1 to 2147483647)
  return optional results. Handle capacity, underflow and zero divisors before committing.

## BigFloat: fractional and astronomically large values

- Signed decimal floating number: 18-digit integer mantissa, exponent in
  [-10^15, 10^15]. Rounds half away from zero at 18 digits. Integer arithmetic only
  (no libm), so the same bits on every platform: safe in ECS ticks, replays and lockstep.
- `parse("1.5e300")`, `text()` (canonical, round-trips), `plus`, `minus`, `times`,
  `dividedBy`, `pow(n)`, `root(n)`/`sqrt()`, `log10()` (about 6e-8 accuracy), `floor()`,
  `rounded(digits)`, `compare`. Overflow returns nullopt, underflow becomes zero.
- `BigFloat::from(BigNumber)` and `toBigNumber()` (floor, nonnegative, <= 4104 digits).
- `approx()` returns a double for presentation only (bars, curves), never for state.

## Formatting for UI

- `formatNumber(value, NumberFormat)` for BigFloat and BigNumber. Notations: `Suffix`
  (1.23K, 4.5M), `Scientific` (1.23e45), `Engineering` (12.3e45), `Letters` (the language's
  suffix table, then aa, ab, ... from the next tier), `Full` (grouped digits with `fractionDigits`). `digits` sets significant
  digits; values below `10^compactFrom` print plainly.
- `numberFormatFor("ru")` and friends give separators and short suffixes for en, ru, uk,
  de, fr, es, pt, it, pl, tr, ja, zh, ko (ja/zh/ko step by 10^4: 万, 億). Unknown tags use English.
- Games override per language from their own localization tables:
  `applyNumberOverrides(format, lookup)` with keys `number.decimal`, `number.group`,
  `number.exponent`, `number.suffixStep`, `number.suffixes` ("K|M|B|T"). Pass a lookup
  over `i18n::Localization` (`has`/`tr`); the engine itself never includes libraries.
- Formatting never touches simulation state; format in the view from the stored value.
- MCP `number_format_preview` (Studio Balance panel) previews any value in every notation and language.

## Persistence and build

- Save via `strategy/Persistence.h` and NativeState (BigNumber kind 1, BigFloat kind 11,
  canonical text), never through double conversion.
- Pure code links `NEMI::lib_big_numbers`, which brings `nemi_fledge`; native OBJECT modules call
  `nemi_native_use_libraries(target big-numbers)`. Native example: `examples/native/strategy`.
- Run `strategy_libraries` (limb carry/borrow, BigFloat rounding, roots, log10,
  pinned determinism sequence, formatting tables, malformed saves) and `strategy_native.py`.

Layered prestige over these numbers is the `prestige-layers` package
(`skills/gameplay/nemi-prestige-layers`). See `skills/catalog.json` for routing.
