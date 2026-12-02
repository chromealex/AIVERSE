# Caverns native Mac integration

Evidence commit `b142c3fbfc1be932259da7f5c65a13d28a2d5681` records the seven native checks in `docs/evidence/planet-caverns-macro-integration-mac.json`. Both targets were rebuilt from `33eff05c7cca716410bd860ca9691d69ac30a14e`. CTest passed all seven tests in 28.92 seconds on macOS 15.6, running x86_64 on Apple Silicon. The Metal scenarios exercised arrival, portal exit, swim, frame rebase and save/restore replay. Elapsed scenario time includes startup and teardown.

Build `aiverse_caverns_planet_demo` and `aiverse_terraweave_caverns_planet_collision_test` with the Release options in the evidence. Run `ctest --output-on-failure --no-tests=error -R '^terraweave_caverns_(demo_|planet_collision$)'` from the build directory.

Flat-world LUMA acceptance is tracked separately. Native Windows CPU tests for Caverns and Arbor are running in the [isolated platform workflow](https://github.com/chromealex/AIVERSE/actions/runs/46943029789).

Windows result `0ff383bac3a9c2fde9c5aef4c1333f9efc511e78` includes the downloaded [`windows-acceptance` JUnit](../evidence/terra-caverns-arbor-windows-dec02.xml). Native MSVC x64 Release ran seven Caverns cases and Arbor (8/8, 0.92 s in CTest) on a Windows Server 2022 runner. [CI job and log](https://github.com/chromealex/AIVERSE/actions/runs/46943029789/job/143682835206). Performance evidence for the flat-world mixed scene and its graph dependencies remain with their respective owners.
