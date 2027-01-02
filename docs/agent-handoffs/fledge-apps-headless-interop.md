# Native and Fledge headless interoperability, 2026-12-29

Test `31ec15e4a8`, host `035a5ec118`, compiler `daf7494932`.
Branch progress from `python3 tools/fledge/progress.py` was 31.3% moved and
55.4% written. Standalone Fledge arm64 and native x86_64 Debug on macOS
both used fixed-point simulation. Their wall times are not comparable.

After rebuilding the game library, the native `nemi_headless/fast` target
linked. A first comparison on the small two-seat fixture in
`tests/tools/fledge_headless_test.py` gave 1632ef13df07a022 after both
60-tick games. The binary save, bot state file and log were identical.
Each program could use the other's save and recording. No commands were
issued on this map, so repeat the check with the installed skirmish project.

```sh
python3 tests/tools/fledge_headless_interop.py "$BUILD_ROOT/mac/nemi_headless" "$BUILD_ROOT/headless-cli/nemi_headless" "$NEMI_TEMPLATES_DIR/skirmish"
```

With seed 7, River Valley ran for 15 seconds of game time. Each side
issued 11 commands. Four spawn events, two training completions and 11
gather events agreed. The tick 160 checksum was 15c82ea3cf372a37.
All of the following matched byte for byte.

- 143396-byte simulation save
- 15164-byte bot sidecar
- 346-byte checkpoint log
- v3 replay through the numeric mode field

The final length-prefixed build ID differs across compilers. Both directions
of replay verified 300 ticks, 22 commands and 15 checkpoints. Both directions
of resume yielded 3c15a646098c2951, the uninterrupted checksum.
The test requires the project and temporary working space beside the Fledge
executable. The current native program still owns special modes. Next compare
a longer battle with combat and extend coverage to the scripted templates.
