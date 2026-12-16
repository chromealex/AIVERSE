# Verification records for existing features

Tested clean main at `affc2c4b13399ef2a48d1397e686e646b932b2d8` in
`feature/aiv210_evidence`. Only the test records and their references change.
No roadmap status, policy, runtime or test expectation changes.

- `agent-feature-reach` and `agent-onboarding-discovery` share
  `docs/evidence/catalog-wizard-210.json`. All six catalog sections passed.
  The catalog check validated 339 skills and 26 intents. C++20 syntax checking
  passed on WizardAgent.cpp. No interactive editor session.
- `docs/evidence/discovery-mcp-210.json` runs the onboarding cases over
  stdio with a prebuilt native Debug server, the editor disabled and the
  checked-out tree as the engine root. Contact shadows matched by intent.
  Physical sky ranked first and returned the expected document. Reading
  an unknown skill returned a tool error. The initial local probe looked
  for an id field on an intent. The recorded probe checks the actual
  intent field and passed all four cases.
- `ci-perf-regress` has the passing fake-renderbench regression in
  `docs/evidence/pose-regress-210.json`. This checks the tool, leaving
  the walk-regression-poses dependency and physical captures separate.

Each JSON file contains the exact command, tested commit, exit status and
digest of its adjacent log. Next, rerun the native editor regressions
against a matching build and check the remaining platform evidence.

## Additional runs at 2a34c8d685f73da683b3addfd38f0cd81b04ef23

The first batch left 205 roadmap entries with pending evidence and two shared mappings.
Its strict audit also surfaced the pending walk-regression-poses dependency.
All runs below used clean source at the commit above.

- `docs/evidence/window-presence-and-export.json` compiles the three named
  test bodies and their check macros directly from the repository using a
  standalone AppleClang driver. All 24 window-presence checks, four runtime
  packaging checks and seven parallel-build checks passed. This checks
  the Windows command generation source on Mac. The platform measurements
  come from the original Windows handoffs, including the cold Release build
  at 7.1 minutes and the Debug PDB idle timeout check. No new MSVC run.
- `docs/evidence/layer-and-genre-checks.json` records a clean dependency
  scan with zero inversions. AppleClang accepted the compute header,
  compatibility include and cube-sphere header with warnings as errors.
  The naming scan found one file with five recorded word hits. The checker
  accepted a neutral fixture and rejected a new identifier and a game
  reference. The fixtures ran outside the checkout with an empty baseline.
- `docs/evidence/walk-poses-verification.json` covers the named poses, stale
  geometry and scene validation. WALK_BIN contains the three standalone
  AppleClang C++20 test executables built from tests/render/WalkStart.cpp,
  tests/render/GeometryInputs.cpp and tools/renderbench/scene_check.cpp.
  Link Json, Fixed and FixedMath for geometry. The recipe validator also
  needs ShaderGraph and PrismaData, PrismaVolumeData and PrismaCompositor.
  The first link without ShaderGraph failed. The native walk translation
  unit needed the same include roots and build definitions as CMake.
  The recorded run passed all three tests and compiled the translation unit.
  Site data validation passed with 293 entries. The old devlog contains
  the four-pose capture. A fresh browser demo and native end-to-end run
  are still pending.
- The same report includes a one-file 64 MiB input scan, 20 memo hits
  and a same-size edit. First scan took 45.75 ms wall, repeat scans
  averaged 117.33 µs, and rehashing took 38.29 ms. Process peak RSS was
  5,308,416 bytes. The file was freshly written and may have been cached
  by the OS. Other builds ran concurrently. This is a startup file I/O
  measurement with a 1 MiB scratch buffer per hash. No GPU work or
  frame-loop allocation was measured.

Next, verify browser and native walk execution and check Mac quick on
the actual integration tree. Keep unrelated records and gates unchanged.

## Independent roadmap entries

Commit `15cac459c8b34551b711f2cba979cc70cfa1b7c0` updates the mappings in
`docs/agents/feature-policy.json`, the bilingual roadmap in
`docs/devlog/systems.json` and the generated `docs/devlog/live/site.json`.
The original XR overview still owns InputFlow XR. Fourteen separate
entries follow the stages in `docs/agents/xr.md` from OpenXR input
through the sample room. Each uses the overview's display system and
5.0.0 target. The Mac render verification in
`docs/agent-handoffs/mac-acceptance-dec05-round2.md` gets its own ongoing
item under render. Its checks extend beyond the completed glass shading
item. All fifteen new items are in progress. Existing statuses, API
paths, dependencies and validation rules remain unchanged.

Checked unique feature mappings and one corresponding roadmap entry per
new ID. Regenerated the feed. Site check passed (293 entries), compute
catalog passed (204 algorithms) and numeric mode check passed. The first
strict audit found zero duplicate mappings and 198 pending roadmap records.
The regenerated site data also made two reports stale. Reran their exact
commands at the commit above. The new logs in `docs/evidence`
(windows-commands-roadmap and pose-regress-roadmap) match the previous
logs byte for byte. Continue with the remaining evidence before integration.
