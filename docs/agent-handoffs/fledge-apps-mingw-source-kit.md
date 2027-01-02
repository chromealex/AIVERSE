# Cross-building Windows x64 headless from Fledge

Branch 6.0.0, base 6de8fcb141, plan 5555a1e2b2, implementation f918da8a51. Baseline 31.4% switched and 59.8% written. This stage keeps native MSVC and the default CI runner.

## Reproduce

Use the release compiler from engine/fledge/generated/VERSION (7e23e18aa9) for creation. The build host then needs only Python, CMake, MinGW and the kit. Use a fresh kit directory on the build volume.

```sh
python3 -B tools/fledge/headless_kit.py create "$KIT" --target-platform win32 --arch x86_64 --mode deterministic
cmake -S . -B "$BUILD" -DCMAKE_TOOLCHAIN_FILE=platform/cmake/mingw-w64.cmake \
    -DNEMI_HEADLESS_ONLY=ON -DNEMI_FLEDGE_HEADLESS=AUTO -DNEMI_FLEDGE_HEADLESS_KIT="$KIT" \
    -DNEMI_PORTABLE_PATHS=ON -DNEMI_BUILD_TESTS=ON -DNEMI_NUMERIC_MODE=deterministic \
    -DNEMI_TEMPLATES_DIR="$NEMI_TEMPLATES_DIR" -DNEMI_FETCH_TEMPLATES=OFF
cmake --build "$BUILD" --target nemi_headless --parallel 2
ctest --test-dir "$BUILD" -R '^fledge_headless_(kit_verify|mingw)$' --output-on-failure
```

tools/fledge/headless_kit.py and build_battle.py pass the target OS to Fledge. The earlier CPU-only probe selected host paths and replay IDs. Kits bind the builder digest, so older kits require regeneration. The explicit Windows target accepts generic deterministic x64 only. Keep project installers, interpreter libraries, catalog bindings and float builds on their existing paths.

apps/headless/fledge/{Only,Default,Program,Runtime}.cmake select the explicit kit, verify it twice and build the executable without a C++ compiler. The unoptimized MinGW link initially lacked fdg_png_encode_small and then compressor symbols. Windows includes pngsmall.c and deflate_compress.c from the pinned runtime. The first path scan found an external path in stb.c.obj. With the new prefix map and portable builds enabled the final PE passed tools/release/release_assets.py scan-paths. Imports were Windows system DLLs without Lua, a MinGW thread DLL or a C++ runtime DLL.

## Evidence and limits

- tests/tools/fledge_headless_kit.py passed all 27 cases. tests/tools/fledge_headless_mingw.py checked production CMake selection, kit dependencies, a changed codec with restored timestamp and incompatible targets. fledge_headless_default.cmake and fledge_headless_only.py passed. Both host-only CTests passed.
- The x64 PE linked. Wine was unavailable, so no Windows execution or timing is claimed. Separately compiled the same emitted program.c and six codecs with Clang -O3 on Mac ARM64. That host probe passed fledge_headless_test.py, the seven fledge_headless_examples.py cases and the new --run test. It recorded a windows-x64 deterministic replay, restored the simulation and replayed all 80 ticks. Both the original native runner and the host probe returned a2c52014bccb568f for Projectiles.
- 30 measured launches each after two warmups, alternating order, seed 7, one worker and 60 simulated seconds. Median C++ versus host probe was 20.049 vs 8.544 ms on Projectiles and 112.387 vs 42.812 ms on Skirmish. Checksums matched. These are host measurements of the target logic.
- .github/scripts/headless-checksums.sh completed all 108 matches (36 installed templates with seeds 1, 3 and 7) for both the original C++ executable and the Mac host probe. cmp found identical checksums and winners.

Next run fledge_headless_mingw_projectiles under Wine and compare the actual PE against the native MinGW runner with the same 108 matches and Release timings before changing any Windows defaults.
