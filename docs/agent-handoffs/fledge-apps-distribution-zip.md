# Headless in engine source ZIPs

Base 0f6d5e7c50. Implementation 609c0ac7db, path scan fix 7797673086.
Compiler 7e23e18aa9. See the [producer](fledge-apps-distribution-target.md),
[archive checks](fledge-apps-headless-sources.md) and [Income](fledge-apps-income-kit.md).

Build a generic standalone configuration on a trusted producer. Use a separate
producer per numeric mode. For example, on macOS arm64:

```sh
cmake --build "$PRODUCER" --target nemi_headless_distribution
python3 -B tools/release/package_engine.py --platform macos --bin "$ENGINE_BUILD" --mac-arch arm64 --out "$OUT" --headless-kit "$PRODUCER/headless-distribution/darwin-arm64-deterministic"
```

Repeat --headless-kit with the float producer's darwin-arm64-float directory
for a dual-mode package. Supplying no kits preserves ordinary packaging.
The packager checks platform, architecture, input and payload digests, pins
the manifest and scans for private paths. A negative fixture initially missed
a parent path. Added parent and temporary roots and reran the test.

AUTO can select the shipped kit when the compiler is absent. Explicit overrides
retain precedence. Use NEMI_HEADLESS_ONLY=ON for a root build with Python,
CMake and a C compiler alone. A checkout without compiler or kit still needs
the native fallback. This stage removes no legacy source files.

## Verification

- Passed fledge_distribution_zip.py (5), fledge_headless_sources.py (6),
  fledge_headless_kit.py (10) and tools/release/test_release.py.
- Produced and reverified both real targets on macOS arm64. Exercised
  package_engine.add_sources on a filtered Git archive with the supporting
  CMake files and Income. Verified 2163 inputs after extraction, including
  six materialized Fledge links and exact line endings for build_battle.py
  and generated/VERSION. ZIP sizes 35231713 bytes deterministic and
  61829529 bytes combined. No complete Studio package, tag or publication.
- Release deterministic extracted build with CXX unavailable and Fledge unset
  selected six C files. Only libSystem linked. Clean path scan. Normal full
  configuration with explicit kit retained C++ for unrelated targets.
  Seven replay variants, cross-save checks (300 ticks, 22 commands, 15 marks,
  3c15a646098c2951), bad AI and Income including 20000 operand pairs passed.
- Skirmish seed 7, workers 0, 120 seconds, dump, warmup and 21 rotated trials.
  Median wall / simulation milliseconds for C++ 257968fad3, standalone Fledge
  0f6d5e7c50 and extracted deterministic kit respectively were 255.41 / 238,
  92.29 / 85 and 92.22 / 84. Same normalized output and e3ecb1b0cd5666b8.
- Combined ZIP, float Release with verified Income, six C units, only
  libSystem, clean path scan. Same Income suite passed. Both replay hosts
  agreed at 5ff28d9a94c05197 over 300 ticks, 22 commands and 15 marks.
  Same benchmark, float standalone vs extracted, 93.14 / 86 and 93.41 / 86 ms
  with checksum 7391f1aacf2f0a9c. No legacy float performance claim.
- Next: check additional platforms before including kits in release jobs.
  Progress 31.3% switched, 58.4% written.
