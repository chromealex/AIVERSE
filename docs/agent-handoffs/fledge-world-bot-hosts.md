# Bot host integration

Base bf2ab84142, compiler 7e23e18aa9. Implementation through ced79400ec.
The progress script reports 31.4% switched and 58.4% written. Remaining
work to write fell from 408622 to 408373 lines. The 249 lines are
implemented in Fledge. No C++ file was removed. Original headers still
serve native actors, consumer libraries and examples.

- [Settings](fledge-world-bot-config.md) 23b106e84f and d146406004.
- [Navigation](fledge-world-bot-navigation.md) 82c1da39ef and 6c15cd656a.
- [Combatant](fledge-world-combatant.md) 35c7de5000 and ba821eb880.
  The first actor_match run failed on the standalone shared actor
  fixture without an active grid. The base passed. Fix 54319befbd
  guards the result query and preserves the fixture.
- [Race drivers](fledge-world-race-bot.md) e467caadb5. Rebuilt the
  generated sim and world objects and replaced those members in a
  separate copy of the Release archive. The direct race probe without
  legacy hint normalization matched 76641b8ba40c6db3 and 0c926092d67310e6
  including the maximum unsigned hint. For 1024 decisions including point
  and progress, fixed C++ 0.333 vs Fledge 0.536 ms, float 0.271 vs 0.541.
- [Tick ownership](fledge-world-race-ticks.md) dc8ff95c69 and
  [wheel rows](fledge-world-wheel-rows.md) a5b1d2edaf.
- [Independent libraries](fledge-core-box-library.md) f8559fb708.

Standalone Release CTest passed 23/23 deterministic and 13/13 float.
module_tests.py passed bot_config, bot_navigation, combatant, race_bot,
race_restore, wheel_rows and actor_match after the fix. Both racing
projects completed seed 3 with restore at 30 seconds for 600 ticks in
both modes. The first generation attempt ran out of temporary storage.
Retried on the designated volume. Complete library tests, native export
consumer, visual and cross-platform checks remain open.

## Release medians and checksums

Nine timed trials rotated after a warmup. Seed 1, workers 0, 120 seconds
maximum. Simulation ms on original deterministic C++ 257968fad3, previous
Fledge, rebuilt Fledge and rebuilt float Fledge. The last two columns
match the respective native checksums. Float native checks ran separately.

| Project | C++ | Previous | Current | Float | Deterministic | Float |
| --- | ---: | ---: | ---: | ---: | --- | --- |
| racing | 57 | 121 | 73 | 74 | 8736642723110005139 | 6128327186385716218 |
| road_race | 25 | 236 | 28 | 25 | 06bbb4b8f58a824c | 94615f8195c899b9 |
| fps_survival | 1968 | 1446 | 1375 | 1407 | 17050293417850250626 | 293750851341259474 |

Float fps_survival previously produced 16051845585005845145. The corrected
command acceptance matches the native value. Both race simulations still
trail original C++. End-to-end road_race took 35.5 vs 42.5 ms, racing
81.5 vs 73.9 ms. Next profile seat processing and history in the shared
actor path and continue retiring native project dependencies.
