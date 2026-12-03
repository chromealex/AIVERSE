# Run android-bench on Windows and with the skirmish template

`tools/perf/android-bench.sh` still defaulted to `templates/skirmish`, which left the engine in b1c578d30, and it did not run on a Windows host.

Implementation paths: tools/perf/android-bench.sh.

- Without `--project`, a full build takes skirmish from `$AIVERSE_TEMPLATES_DIR`, or from the folder `tools/pkg/fetch_templates.py` prints, like the other test scripts. `--no-build` and `--fast` need only the name.
- `ANDROID_SERIAL` picks the device when several are connected; without it the first one is used, as before.
- Windows (Git Bash): `aapt2.exe`, `aiversebuild.exe`, `--config Release` for the multi-config host build, `\r` removed from the adb output of thermal and battery, device paths kept out of MSYS path conversion, Windows-style `--project` paths.

Verification at c6c26b390 (PR 294): Windows 11 Git Bash, Galaxy S7 and Galaxy J5 connected (J5 listed first), `ANDROID_SERIAL` set to the S7. The full build (host aiversebuild, Android APK, both ABIs) and `--cases quick` passed, and so did `--no-build`. The full build ran with the Android job limit of PR 293 applied locally, because without it the NDK build runs out of memory on this machine. macOS and Linux runs were not repeated; `--fast` and `--profile` were not run on Windows.

The stop on a failed template install was added in 7891a1ae2. It was checked with `fetch_templates.py`: a working install prints the templates folder, and a failed one prints nothing, so the script stops at the missing `skirmish/game.json`.
