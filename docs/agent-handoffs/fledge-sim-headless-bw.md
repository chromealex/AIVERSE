# Twin Valleys bot comparison

Implementation 00cbc03d7c.

Branch `codex/nemi-dec29-port`, starting revision `a795a10738`.
Last tracker 31.3% switched and 56.0% written.

`tests/tools/fledge_headless_bw.py` follows bwaiRules, bwaiMap,
bwai_matches_finish and bwai_config in `games/bunker-wars/tests/BwAITests.inc`.
Each temporary project uses the installed Shroom Wars manifest, rules and
Twin Valleys map. It sets the controller to bw and changes both bot names.
Seed 3 covers expert/easy, hard/bishop, ashley/expert and boss/normal.
Boss inherits expert with minGroupSize 8. The sample rules contain comments
that failed a plain JSON read, now handled by the shared project loader.

The comparison requires active commands from both players, matching slot
summaries, winner, every 20-tick checkpoint and the final checksum.
It compares the entire RTRP v3 stream including command payloads except
the trailing build ID, plus the save and both decoded bw seat records.
Each runner plays the other's replay, then loads the other's 12-second
save with its sidecar and checks every remaining checkpoint through the
end. The default 60 seconds is a sample, not a match completion test.

## Run after the build window opens

Use two separate compatible build directories on the build volume.
Set `NEMI_TEMPLATES_DIR` to the installed package directory and
`NEMI_FLEDGE_SOURCE` to the pinned checkout with a release compiler.
Check that the project registration exists before configuring.

```sh
test -f games/bunker-wars/native/project_ai.fdg || exit 1
for mode in OFF ON; do
  cmake -S . -B "$BUILD_ROOT/bw-$mode" \
    -DNEMI_BUILD_HEADLESS=ON -DNEMI_FLEDGE_HEADLESS="$mode" \
    -DNEMI_NATIVE_DIR="$PWD/games/bunker-wars/native" \
    -DNEMI_CONTENT_DIR="$NEMI_TEMPLATES_DIR/shroomwars" \
    -DNEMI_FLEDGE_SOURCE="$NEMI_FLEDGE_SOURCE" \
    -DNEMI_NUMERIC_MODE=deterministic || exit 1
  cmake --build "$BUILD_ROOT/bw-$mode" --target nemi_headless -j4 || exit 1
done
python3 -B tests/tools/fledge_headless_bw.py \
  "$BUILD_ROOT/bw-OFF/nemi_headless" "$BUILD_ROOT/bw-ON/nemi_headless"
```

These binary paths assume a single-configuration generator. OFF links
the seven native module sources and the project's generated Fledge decision
library through `engine/game/native/Build.cmake`. ON stages project_ai.fdg
and sibling decision modules through `apps/headless/fledge/Program.cmake`.
The two paths share decision kernels. This comparison checks the host,
world projection, calls, state and command conversion. A generic build
without project policies cannot run the bw cases. Float replay build IDs
restrict playback, so the script targets deterministic builds only.

Ran `python3 -B tests/tools/fledge_headless_bw.py --self-test` on the
installed sample. All four temporary projects passed preparation and
readback. No CMake, headless binary, playback or save exchange ran.
The project policy entry is now available. Next build
both runners and run the comparison. Use `--case bishop` for isolation
or `--seconds 1200` for the native long-match horizon.
