# System language tags on Apple platforms

2026-12-29, base `a69bfb15fc`, Fledge `daf7494932`. `python3 tools/fledge/progress.py` measured 31.2% moved and 55.4% written before this build fix.

The full Debug build on macOS stopped in `engine/i18n/SystemLanguage.cpp`. CoreFoundation's MacTypes and the generated C library both declare `Size` and `Style`. Keep the OS query by itself and move the existing Fledge call into `GameLanguage.cpp`, where the other language choices already run. The public signature stays the same. No change to platform order, overrides, or the generated ABI.

Compared with `05ccf3ce09^` in SystemLanguage.cpp. The old addTag normalized each tag and kept the first nonempty occurrence. The new test exercises an empty list, blank tags, underscore and hyphen duplicates and preference order through `game_texts.tags`.

- Both files passed Clang C++20 syntax checks for macOS x86_64 with the shipped generated header.
- `fledge test system_languages_test.fdg` passed 15 tests including imports, via a temporary link in `engine/fledge`. The duplicate wrapper invocation was stopped during staging on a slow disk.
- Rebuild `nemi_i18n_tables` and run the locale tests after the ongoing full build. No iOS checks yet.
