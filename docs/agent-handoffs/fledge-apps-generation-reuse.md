# Headless map reuse and host integration

Base 43e3488566. Catalogue 72a7ab0d8a, generation 3530e6247c, native
entity qualification c81b50e9c7, retained source 31a4ebb08c. Pinned 7e23e18aa9.

The old readiness check and current one both consult map_made.wanted.
The old host rebuilt a JSON string by recursively visiting the match document.
match_setup already stores the generator output in game_core.MapSource.
The reporter can use that text. It still parses and writes the document for
the canonical hash, including raw project fields. No change to saves or ticks.
The test independently builds the original document and compares its traversal
against the source returned by the new host. The interpreter ran 320 tests in
each numeric mode with no failures.

## Integration on macOS arm64 Release

- Regenerated nemi_fdg and nemi_game_fdg. The first native Gather compile exposed
  an ambiguous Entity from the generated header. Qualified the ECS type explicitly.
  Recompiled both Gather sources with the new apps object against the cached
  native libraries. tests/tools/fledge_community_host.py passed in deterministic
  mode. No provider or network was used.
- Recompiled the native CLI with the changed C units against the existing
  libraries in both modes. The linker capped common section alignment at 0x4000.
  Compared the CMake standalone builds with the new native runners using
  tests/tools/fledge_headless_generation_cli.py. Matched request, exported map,
  report, quiet, error and replay. Digest 5c60962bee7424b2, checksums
  a9a0b24d04233d1c deterministic and bf71d438bc7e4301 float.
- Before source reuse, 101 rotated runs after warmup of the deterministic
  field fixture (36x24, seed 7, workers 0, one second, record and export)
  took median wall times 25.409 ms prior native, 25.775 ms revised native,
  5.655 ms prior standalone kit and 5.775 ms revised standalone.
  The small slowdown in this short process benchmark motivated source reuse.
  The fallback still marshals metadata over the ABI.
- Rebuilt both standalone targets after reuse and repeated both CLI comparisons
  successfully. In the same order within each run, 101 samples at 36x24 gave
  27.473 / 27.852 / 6.588 / 6.513 ms deterministic and
  26.749 / 27.396 / 6.290 / 6.338 ms float. At 144x96, 31 deterministic samples
  gave 147.280 / 147.523 / 13.162 / 13.210 ms (fe8a2ce4b5aab66b).
  All four runners agreed on each report and checksum. Standalone was faster
  than the prior native runner in every case. The native fallback got slightly
  slower. These timings do not establish an improvement over every prior kit.
- Next: profile native metadata conversion separately before changing the ABI.
  No legacy files removed. Shared progress before integration 31.3% switched,
  58.4% written.
