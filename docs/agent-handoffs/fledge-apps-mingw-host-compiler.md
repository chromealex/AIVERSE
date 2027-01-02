# MinGW headless from the pinned host compiler

Release 6.0.0, base b73283b26b, plan 39dd61c616, implementation c0db727648. The source counts remain 31.4% switched and 59.8% written. This stage extends build selection and validates the Windows executables. It removes no C++ source.

## Selection and reproduction

In apps/headless/fledge, Default.cmake and Only.cmake accept a pinned, explicitly supplied checkout for generic deterministic Windows x64 MinGW. Standalone.cmake selects the compiler executable for the build host. Program.cmake emits for windows and x86_64. Distribution.cmake creates and verifies the corresponding source kit. An explicit kit wins even when invalid. An ambient checkout alone does not opt a cross build into this path. Leave project installers, interpreter builds, explicit rules, unsupported modes and MSVC unchanged.

Use a release build of engine/fledge/generated/VERSION (7e23e18aa9) and the existing locked dependencies. Set the checkout and template variables explicitly.

```sh
cmake -S . -B "$BUILD" -DCMAKE_TOOLCHAIN_FILE=platform/cmake/mingw-w64.cmake \
    -DNEMI_PORTABLE_PATHS=ON -DNEMI_HEADLESS_ONLY=ON -DNEMI_BUILD_TESTS=ON \
    -DNEMI_FLEDGE_HEADLESS=AUTO -DNEMI_FLEDGE_SOURCE="$NEMI_FLEDGE_SOURCE" \
    -DNEMI_NUMERIC_MODE=deterministic -DNEMI_FETCH_TEMPLATES=OFF \
    -DNEMI_TEMPLATES_DIR="$NEMI_TEMPLATES_DIR"
cmake --build "$BUILD" --target nemi_headless nemi_headless_distribution --parallel 2
ctest --test-dir "$BUILD" -R fledge_headless_mingw --output-on-failure
python3 -B tests/tools/fledge_mingw_compare.py --native "$CPP_EXE" \
    --fledge "$FDG_EXE" --templates "$NEMI_TEMPLATES_DIR" --repeat 12
```

For timings use two Release trees with the same MinGW toolchain. CPP_EXE comes from the desktop build with NEMI_FLEDGE_HEADLESS=OFF and client, tools and server off. This uses apps/headless/main.cpp with the existing mixed engine. FDG_EXE comes from the C-only build with the explicit Windows source kit. Both used Wine 11 on macOS with a warm server. Ninja was unavailable, so the builds used Unix Makefiles. The first C++ link failed on Winsock imports. platform/cmake/Fledge.cmake now propagates ws2_32 for the static Windows system library. Relinking passed.

## Checks

- tests/tools/fledge_headless_mingw.py covers source selection, wrong host suffix, incomplete checkout, mode and explicit kit precedence. The source build passed both CTests and the Release kit passed three, including Projectiles under Wine. Desktop configuration selected the standalone link graph. Portable PE scans passed. The checkout, offline kit and CMake distribution emitted identical program.c. The unoptimized source and kit executables also matched on all four cases.
- tests/tools/fledge_headless_default.cmake and the C-only configuration checks passed. The speed helper passed six unit tests.
- tests/tools/fledge_mingw_compare.py matched checkpoints, reports, save bytes, AI state, restore and replay in both directions and rejected truncated saves. Four-second Projectiles results were a2c52014bccb568f (demo), f29a3d377c491b11 (ballistic) and aae5869eb32b4577 (planet). Skirmish ran 1200 ticks and 46 commands with seed 7 and one worker, ending at 640ddf7bef24bc00.
- Twelve alternating measured pairs after warmup on 60 simulated seconds of Skirmish gave medians of 3449.012 vs 432.866 ms wall time and 3084.5 vs 233 ms in the loop, C++ then Fledge. Mean step medians were 2170.255 vs 91.481 microseconds and p95 medians were 2612 vs 131.5 microseconds. These numbers include translation under Wine. Native Windows hardware remains unmeasured.
- The Windows Fledge Release executable ran .github/scripts/headless-checksums.sh under Wine for 36 templates with seeds 1, 3 and 7. All 108 checksums and winners matched the original Mac ARM64 C++ runner from 257968fad3. Repeated all 108 with the Windows Release C++ runner under Wine using the same project and seed arguments. The ordered result files were byte-identical across all three runs.

Next validate the built-in Strategy and Libraries factories with a generic kit and preserve the rebuild guard against changed inputs. Keep the Windows CI defaults until native coverage is available.
