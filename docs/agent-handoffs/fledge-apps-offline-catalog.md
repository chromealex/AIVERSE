# Standalone project kits without a compiler checkout

Base `fe967c94bf`. Selection `dd6b681046`, producer and verifier
`b4262394d5`, paired Mac kits `8a015cc5c7`, integration test
`f0363a4f72`, float replay checks `194bab689a`. Commands in
docs/fledge/apps.md. A trusted producer validates all map registrations
using wizard_catalog.fdg. Consumers require matching engine inputs,
manifest, payload, simulation scripts and ordered registrations on every
map. The configured build checks the script digest and kit again even
when timestamps do not change. The manifest cannot authenticate a producer.

Created real arm64 macOS kits for triggerlab with the delayed cells.lua
script and unmodified Lua Lab grid.lua in both arithmetic modes. Built
Release with NEMI_HEADLESS_ONLY=ON, no Fledge checkout, compiler variables
unset and CXX pointing to a nonexistent file. No C++ toolchain was used.

- tests/tools/fledge_project_kit_auto.py passed in both modes. Changed
  imported bytes, changed registration, malformed manifest and wrong digest
  all rejected. Each restoration selected the standalone runner again.
- Release CTest passed 21/21 fixed and 11/11 float, plus 27/27 in the
  existing compiler build. Python kit checks passed 4/4 catalog and 10/10
  selected kit cases, including universal selection with a compiler double.
  No real x86_64 or universal binary was built for this stage.
- All 108 fixed CI rows matched C++ byte for byte. The first comparison
  used the wrong directory for the reference. Comparing the generated
  output with the original saved reference succeeded.
- C++ reference `257968fad3` in both modes, seed 1 and workers 0. The
  initial float replay exchange returned 2. game/replay.fdg requires an
  exact build identifier for float. Added --different-float-builds to
  explicitly require rejection in both directions and test each local
  replay. The default still checks both cross-build replays. All four
  scenarios agreed on logs, checksums, save and AI data and cross-load
  in both modes. The kit is bound at build time. Like the original CLI,
  its executable can still run other supported projects via --project.

Median wall time in ms for tests/tools/fledge_project_late_require.py
with --repeat 9 --seconds 60, alternating order after warmup. Modes ran
sequentially. These figures compare whole programs including startup.

| Script | C++ fixed | Kit fixed | C++ float | Kit float |
| --- | ---: | ---: | ---: | ---: |
| nested_import | 134.58 | 54.77 | 130.10 | 55.57 |
| call | 132.69 | 70.11 | 129.42 | 67.05 |
| cells | 150.96 | 68.77 | 129.84 | 56.13 |
| registered | 149.59 | 63.31 | 152.74 | 71.00 |

Progress remains 31.4% switched and 59.1% written. OFF, builds without
a suitable kit or compiler, protected builds and unported custom native
factories still retain the C++ runner. Next compare the remaining
PlaytestHost report finalization with game/playtest.fdg across headless
and editor callers before retiring duplicate native logic.
