# Compiler-free Income selection

Base 0f6d5e7c50, implementation 1a67ec4c96, pin 7e23e18aa9. Shared progress 31.3% switched and 58.4% written. Plan docs/fledge/apps.md, manifest docs/features/fledge-apps.json.

## Scope and evidence

The generic runner already registers income via engine/fledge/game/project_modules.fdg and resource_goal.fdg. Compared examples/native/income/Income.cpp and its CMakeLists.txt against that registration. The v1 createIncomeModule factory binds IncomeLivePatch. Its Q16 amount and resource index feed the same living-player stock updates at tick zero and once per second. The typed factory in that file has a different state contract. See [the prior executable comparison](fledge-apps-income-auto.md) for stock and checksums.

apps/headless/fledge/Default.cmake now conveys the verified Income decision from ordinary AUTO to kit selection. This is the sole exception for an explicit native directory without an installer. A distribution kit still excludes installers and custom rules. Both kit paths require the Skirmish pairing, exact module declaration, normalized source fingerprint, ordinary platform and numeric checks and valid kit contents. The existing kit check depends on a fresh factory verification even when source timestamps do not change. No edits to the kit format, runner or release process.

## Checks

- python3 -B tests/tools/fledge_headless_kit.py -v passed 9/9 in 39.611 s. The new Income test uses the real project sources, a tiny compiler double producing a generic x86_64 float kit, an unavailable compiler at configure time and one CMake cache. Explicit and distribution kits select standalone. Another template, a copy in a different directory, hot reload and added project_native or project_ai files decline selection. Replacing the declaration or implementation while restoring mtime fails the build target nemi_headless_kit_check, then declines AUTO on reconfigure. Restoring each original selects standalone again.
- cmake -P tests/tools/fledge_headless_default.cmake passed.
- cmake -DCHECK_INCOME_FACTORY_ONLY=ON -P tests/tools/fledge_headless_auto.cmake passed.

No heavy builds or fresh runtime parity runs. At integration, point NEMI_NATIVE_DIR to examples/native/income with Skirmish, a matching production kit and no compiler, build nemi_headless and run fledge_headless_income in both numeric modes.
