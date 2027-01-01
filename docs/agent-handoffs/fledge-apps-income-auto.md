# Standalone Income for Skirmish

Base `b20237c3d3`, implementation `c71bcc1ae1`, pinned compiler `7e23e18aa9`. Latest shared progress was 31.3% switched and 58.4% written.

## Selection

`engine/game/native/Build.cmake` resolves the native directory before headless selection but loads the registry later. The stock `examples/native/income/CMakeLists.txt` declares only version 1 `createIncomeModule`. Its IncomeLivePatch setup stores the signed Q16 amount and resource index. It credits each living player at tick zero and at one-second intervals, even above storage capacity. The standalone `project_modules` registry already supplies this through `resource_goal` and registers the legacy tick callbacks. No staged project installer is needed.

`apps/headless/fledge/Default.cmake` selects that owner only for the normal Skirmish path with the explicit repository Income directory. Check both the declaration and the normalized implementation fingerprint because the same source also exports a typed factory. An extra entry, an edited implementation, an installer override, a linked directory or linked source files retain native selection. Recheck parity before revising the fingerprint after a source change. Existing compiler pin, hot reload, protected build and explicit OFF rules still apply. The generic standalone CLI can load a separate project through `--project`. No new simulation logic or change to the root build.

## Checks

The full `tests/tools/fledge_headless_auto.cmake` fixture passed with the pinned checkout. Both deterministic and float cases switched with the right pairing and declined another template, an external copy, hot reload, protected content and explicit OFF. The test also rejected an added module and a changed implementation. After that run the direct predicate checks moved to the beginning of the fixture and ran via `cmake -DCHECK_INCOME_FACTORY_ONLY=ON -P tests/tools/fledge_headless_auto.cmake`. The full configuration matrix was not repeated after that test-only change.

Compared existing fixed-mode C++ Income x86_64 and standalone Fledge ARM64 executables on a working copy of the installed Skirmish game.json, maps and rules. Ran `--project DIR --workers 0 --max-seconds 4 --seed 7 --checksum-log FILE`. In the last two cases the rules declare income with the given amount and gold as the resource.

| Amount | Gold per player at tick 80 | Both final checksums |
| --- | ---: | --- |
| No module | 350 | 6fa4b5d1ece1c8fd |
| 5 | 370 | 8e14039fac5ef719 |
| 9.25 | 387 | 290df55fa15a67bf |

The two-runner `tests/tools/fledge_headless_income.py` invocation hit a 140 second outer timeout while the build disk stalled. After recovery the complete retry passed, including original, capped and edited divergence ticks -1, 21 and 1, plus sandbox diagnostics, admission and duplicate selection.

No new binaries were built. Float execution of the installed project remains a separate integration check. Other native directories still require their own owner and admission evidence.
