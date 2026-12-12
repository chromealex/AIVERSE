# numeric-mode — handoffs

## Stage 1: core scalar, build option, guard (stage commit `eb811853422658376675eb4baf20f4b6feb2a6b4`, branch `claude/project-thread-89lirq`)

Owner: core (thread "Сделать fixed point опциональным"). Owner decision 2026-12-12: build-time numeric mode per
project, float by default; deterministic fixed point only for lockstep / rollback over inputs / cross-machine input
replays and checksums. Plan and audit: https://claude.ai/artifact/JkMuke1F8P2BnvbLkHkJed, docs/numeric-mode.md.

- Architecture/API: `engine/core/NumericMode.h` (`NumericMode`, `kNumericMode`, `kDeterministicSimulation`,
  macro `AIVERSE_NUMERIC_FLOAT`). `engine/core/Fixed.h`: `Fixed::bits()`; `FloatReal` (double, Fixed-compatible
  interface, implicit exact conversion from Fixed, explicit `toFixed`); `Real` = Fixed | FloatReal;
  `BasicVec2/3<S>` with `Vec2/Vec3` (Real), `FxVec2/3`, `FloatVec2/3`; float overloads of fxAbs/Min/Max/Clamp/Sqrt,
  moveTowards. `engine/core/FixedMath.h`: float overloads of turn trig, fxNormalize, fxCross (Fixed versions now
  take FxVec3). CMake `AIVERSE_NUMERIC_MODE=deterministic|float` (default deterministic until the areas migrate).
- Guard: CTest `numeric_mode_debt`, `tools/numeric/check_numeric_mode.py`, debt `tools/numeric/numeric_mode_debt.json`
  (baseline rewritten on the merged tree: 421 files, 3584 uses of raw/fromRaw/kFracBits/kOne outside engine/core, including SPATIUM sphere code that landed in parallel; only shrinks, `--lower`).
- Tests: CTest `numeric_mode`, `numeric_mode_float` (`tests/numeric_mode_test.cpp`).
- Changed paths: CMakeLists.txt, engine/core/{Fixed.h,Fixed.cpp,FixedMath.h,FixedMath.cpp,NumericMode.h},
  tests/numeric_mode_test.cpp, tools/numeric/*, docs/numeric-mode.md, docs/features/numeric-mode.json,
  docs/agents/feature-policy.json, docs/devlog/systems.json (ecs/fixed-point-optional in-progress).
- Evidence (real, Linux cloud, GCC 13 / Clang): docs/evidence/numeric-mode-stage1-linux.json (both modes, -Werror,
  portable 128-bit mul path, guard) and docs/evidence/numeric-mode-stage1-unit-tests.json (deterministic build,
  aiverse_tests 279625 checks, 0 failed, all determinism/replay goldens). Every engine translation unit (2199) passed
  -fsyntax-only in the deterministic build; failures there were only missing generated third-party headers (spirv,
  grpc), none from this change. NOT RUN: Mac quick gate, MSVC, Android, iOS, web, GPU backends.
- Risks: Fixed.h now includes <bit>, <cmath>, <limits>. A whole-engine float build does not compile yet (expected).
- Next: stage 2, migrate .raw/kFracBits users area by area (debt counter), starting with engine/core matrices and
  engine/sim; stage 3 protocol mode tags (Replay, saves, handshake, Rollback refusal). NAV/SPATIUM via coordinator.
