# Float RTS catalog comparison

Implementation 56b9237fd2.

Base `3bccd66d7e`. Latest progress before landing was 31.3% switched and 56.0% written.

`tests/tools/fledge_headless_float_catalog.py` takes the 30 RTS package names from the opening list, including skirmish. It excludes the separate lua_lab and triggerlab fixtures and never compares float checksums to the fixed-point opening values. Run with native and Fledge float executables built for the same OS, architecture and engine release. The directory containing the Fledge executable must allow temporary directories and symbolic links.

```sh
python3 -B tests/tools/fledge_headless_float_catalog.py --self-test
python3 -B tests/tools/fledge_headless_float_catalog.py "$NATIVE_FLOAT" "$FLEDGE_FLOAT" "$NEMI_TEMPLATES_DIR"
```

The test follows `apps/headless/main.cpp`, `engine/sim/Replay.cpp` and the existing skirmish interoperability check. Each project runs with seed 7 for up to 15 seconds, with all three restore checks from tick zero, a save at two seconds and an unconditional final log row. Compare player and event reports, raid and progression output, every checkpoint, the save and bot sidecar, and replay bytes up to the build ID. Both executables must accept their own recording, reject the other build's float replay and continue the other save with every remaining checkpoint. A missing continuation fails. Failures are collected across projects.

The self-test passed with synthetic replay trailers and checkpoint rows, including rejected wrong architecture, mode, tick and final sum. A separate mocked subprocess run completed all eight calls for one fixture. No binary ran, no package checksum was certified and no default changed. Next run the second command on the installed catalog and limit selector changes to verified projects.
