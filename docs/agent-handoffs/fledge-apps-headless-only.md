# A root build of nemi_headless with no C++ toolchain

Implementation e5124a7040 on 36b6c9f367. Port compiler 7e23e18aa9.
The previous desktop configure enabled CXX, native registries, editor and
client dependencies before deciding which host to use. The standalone
target already accepted only C. The root can now select this same target
before probing CXX. It uses the common template package settings, native
directory resolution, AUTO check, project staging and kit verifier.

With the pinned checkout and locked packages available, choose a fresh
build directory on the designated volume and run from the engine root.

```sh
cmake -S . -B "$BUILD_DIR" -DNEMI_HEADLESS_ONLY=ON -DCMAKE_BUILD_TYPE=Release \
  -DNEMI_FETCH_TEMPLATES=OFF -DNEMI_PORTABLE_PATHS=ON
cmake --build "$BUILD_DIR" --target nemi_headless
ctest --test-dir "$BUILD_DIR" --output-on-failure
```

This assumes installed templates. Provide FLEDGE or NEMI_FLEDGE_SOURCE
as for desktop, or a trusted matching NEMI_FLEDGE_HEADLESS_KIT without
a compiler. Select the numeric mode as in a desktop build.
An unsupported project stops configuration even with explicit ON. Use
the normal desktop build for unported factories, unsupported Lua,
protected readers and hot reload. The C++ registry test remains in the
desktop suite. The community helper has its own separate target there.

## Checks

On Apple arm64, configured a fresh root with CXX pointing to a missing
executable. The cache contained no C++ compiler. Release compiled
program.c, gpu.c and four codec files. Only libSystem appeared in
the executable's dynamic library list. The separate regular root
configuration listed 1546 C++ compilation entries across the engine
and the same six C sources for nemi_headless. The native registry
test passed with C++ enabled.

The new configuration test reused one build across fixed, float, Pulse,
unsupported factories, protected content, OFF and hot reload. The
first Release runner matched C++ 257968fad3 in the four checksum
logs described in fledge-apps-playtest-output.md and replayed all eight
cross-host recordings. After merging the other stages, module_tests.py
passed headless_rules, rigid_step, headless_playtest and headless_bench.

## Combined Release

At e4f367c396 a second fresh C-only root passed all 23 CTests (9
configuration and tooling checks, 14 runner checks), playtest_headless,
template precedence and all six catalog cases against native Lua with
cross-replay. The same four long matches and eight cross-replays with
257968fad3 passed. Only libSystem linked dynamically. The release
path scanner passed. The desktop configuration was checked separately
before the merges. No full desktop rebuild, kit generation, float
runtime check or Windows/Linux build was performed in this stage.

Arm64 deterministic Skirmish, seed 7, workers 0, dump, 120 seconds.
Rotate executables, warm up once and take the median of 21 runs per executable.
The two CMake Release builds used -O3. All normalized outputs and
checksum e3ecb1b0cd5666b8 matched.

| Program | Wall ms | Simulation ms |
| --- | ---: | ---: |
| C++ 257968fad3 | 256.29 | 239 |
| Direct Fledge build from 36b6c9f367 | 138.87 | 131 |
| CMake Fledge combined | 93.39 | 86 |

This measures the shipped build choices together with source changes.
It does not isolate a language or compiler effect. Previous shared
progress 31.3% switched, 58.4% written. The mode removes the build
dependency on C++ for eligible users. The compatibility source is still
needed in regular builds. Next check the offline distribution and
remaining native project factories before retiring that source.
