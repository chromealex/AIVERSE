# Headless library demo installed as a project copy

Base 18489d1cd7, registration 7a88a95f04, test e7bc9643a8.
The last shared progress measurement was 31.4% switched and 59.3% written.

## Scope

The regression in tests/tools/fledge_headless_libraries.py creates a fresh
Skirmish project named Library Copy with manifest ID com.aiverse.librarycopy.
It installs the complete examples/native/libraries directory under native,
checks the bytes against the originals and checks the library_demo v8 factory
declaration. The first launch goes directly through the new directory name.
The only native module in rules.json is library_demo. The example's
systems-settings.json stays unchanged while explicit settings change.

## Comparison

Rebuilt only the 12 consumer translation units of the installed copy and
a createLibraryDemo registrar against existing Release headless objects
and libraries in each numeric mode. All C++ inputs matched the reference
at 257968fad3. The extra project_native.fdg belongs to Fledge only.

Run with an installed template, a standalone executable and a corresponding
native executable that registers the example in the same numeric mode.

```sh
python3 -B tests/tools/fledge_headless_libraries.py "$FLEDGE_RUNNER" \
  "$NEMI_TEMPLATES_DIR/skirmish" "$MODE" --native "$NATIVE_RUNNER"
```

All four prebuilt standalone executables tested (two per mode) passed.
The 240-tick seed 3 logs matched byte for byte both with default settings
and after configuring abilities, aim solver and locomotion. The seed 7
interop run gave 300 ticks, 22 commands and 15 checkpoints per case.

| Module settings | deterministic | float |
| --- | --- | --- |
| Default | 0706ba38d666476b | 8ddeae65fac1af45 |
| Abilities and aim solver | e032bc831d0efd2d | eae6ce9fbe4aba17 |
| Copy with coyoteTicks 7 added | 8cdfcc9e74a21893 | 11a4687e5b240b76 |

Save files, bot sidecars, logs, rollback dumps and replay payloads matched.
Both runners restored the other's save. Deterministic playback crossed builds.
Float correctly rejected the foreign build label and replayed its own file.
Malformed sidecar errors also matched.

No runtime change was needed. This stage exercises already compiled factories.
The CMake AUTO selection and changed-source rejection tests are separate.
The integration owner is measuring speed using the same native executables.
