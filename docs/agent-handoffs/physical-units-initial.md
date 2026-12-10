# Medical SDK 0.1 — physical-units

2026-12-03 · feature/medical_sdk · base aee776cb1a44b2a477faedeb3b0025fe068ec102

One active capability, shared Fixed arithmetic. Physics roadmap and delivery policy own physical-units. No new ECS state, solver or package. Scope and acceptance in https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md, exact files in docs/features/physical-units.json. API proposal uses explicit unit tags and checked Q47.16 conversions. Preserve Fixed and all existing wire formats. Primary risks are overflow and resolution loss. Native tests and CI NOT RUN at planning time. Next implement 0.1 and test reference pairs, invalid dimensions and limits.

Planning commit e1eb3039443386a9097718d21b5187dc4ae187eb on feature/medical_sdk added https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md, docs/devlog/systems.json roadmap, docs/agents/feature-policy.json, docs/features/physical-units.json and this handoff. Python count found 40 unique module rows. Python 3.8 scaffold failed on Path.is_relative_to, Python 3.12 scaffold succeeded. No runtime changes or CI.

## 2026-12-03 · 0.1 native API

Branch feature/medical_sdk, implementation and tested SHA 2e04078541b39ec194226cd2410e55fdfe4d22f0.
Files: engine/core/PhysicalUnits.h, tests/physical_units_test.cpp, CMakeLists.txt,
skills/gameplay/aiverse-physics/SKILL.md, https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md, docs/devlog/systems.json,
docs/features/physical-units.json and .gitattributes for the evidence digest.
Header-only aiverse::units::Quantity, convert, symbol and parseUnit. No ABI change
to Fixed, existing saves, physics or Replay. Persist symbol plus exact signed raw.
No UI or mutable world state. Reference tests cover 30 symbols and 12 dimensions.
Conversion uses bounded integer operations, no allocation and no GPU. Small values
may round to zero. Keep precision-sensitive data in the original unit.

AppleClang 17 macOS arm64. B=$BUILD_VOLUME/AIVERSE-builds/medical-sdk,
TMPDIR=$B/tmp/, CLANG_MODULE_CACHE_PATH=$B/modules. Configured with
`cmake -S . -B "$B/debug" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_OSX_ARCHITECTURES=arm64 -DAIVERSE_BUILD_CLIENT=OFF -DAIVERSE_BUILD_STUDIO_HTML5=OFF -DAIVERSE_BUILD_TESTS=ON`.
Exact build and verification argv in docs/evidence/physical-units-mac.json and output in
docs/evidence/physical-units-mac.log.txt. Target aiverse_physical_units_test built,
`./run-tests.sh --no-build --build-dir "$B/debug" --filter "^physical_units$"` PASS 1/1,
optimized NDEBUG UBSan PASS, catalogs and skill tests PASS. Summary retained under
$B/debug/test-reports/20261203-122144-33859/summary.txt.
CI, other platforms and merged-tree quick NOT RUN. This is branch evidence only.
3.2.0 note candidate: deterministic conversion of physical quantities. Pair with
the first visible measurement demo for the devlog. Next 0.2: audit coordinate frame,
scene transform and calibration owners, then register a separate manifest and test
round trips, axis orientation and singular frame rejection.
