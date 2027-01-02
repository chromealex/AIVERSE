# Verified headless sources in SDK packaging

Registration 4de60a70fc, implementation c4304a1fe4, producer coverage b067a24d25 on merged 4758bf115a. Latest shared progress was 31.4% switched and 58.9% written.

## Packaging

`tools/release/package_engine.py` now builds the generic source distribution target for SDK builds that advertise it. `apps/headless/fledge/Program.cmake` records only the eligible CPU slices. The root configuration clears that cache entry before every selection, including transitions to native, imported and bound runners. Older builds without a producer still package normally.

Use trusted build trees only. Packaging runs CMake targets. A cache or SHA-256 manifest is not proof of authorship. Automatic selection checks both the checkout and build directory, platform, mode and required CPU slices. It uses no compiler or command path from the cache. Only the exact directories for this configuration are eligible. The existing verifier, path scan, Git snapshot check, streaming hash check and per-slice manifest pins remain in force.

- `--headless-producer BUILD` selects a separate trusted build of this checkout. A missing producer is an error. This also supports a standalone producer with `NEMI_HEADLESS_ONLY=ON`.
- `--headless-community` additionally requests the paired `nemi_community_distribution` from a producer providing that target (3a0ecf7abf). The standalone-only producer disables that host.
- Explicit `--headless-kit DIR` options bypass production as before. `--no-headless-kits` opts out. Stale source kits are rejected without overwriting them.

## Verification

- `tests/tools/fledge_distribution_zip.py` 8/8, `tests/tools/fledge_headless_sources.py` 6/6 and `tools/release/test_release.py` passed. The compiler double originally assumed a single CPU. Its allowed slices now come from the test, and the universal fixture builds and runs the extracted C executable. The paired target command was tested with a mock and existing paired kit ZIP tests. No release workflow, tag or publication ran.
- Generated two real deterministic Darwin kits using the pinned checkout and repeated the producer check with CMake. A complete Git tar (36,475 entries) passed the source validator for the arm64 manifest (2,221 inputs, six materialized links). A filtered tar initially omitted the shader link targets and was correctly refused. With those included, the SDK source writer put both slices into an 88,114,224-byte test ZIP covering the headless source subset. No Studio binaries were packaged.
- Extracted the real source ZIP with the Fledge checkout variables and explicit kit unset. Root `NEMI_HEADLESS_ONLY=ON`, portable arm64 Release, C only, passed `fledge_headless_kit_verify`, `tests/tools/fledge_headless_test.py` (1632ef13df07a022, 60 replay ticks, three checkpoints) and the release path scan on the executable.
- Compared that runner against the earlier arm64 C++ Release reference with `tools.fledge.headless_speed.measure` and `compare`. Checked matching architecture, mode, C compiler and flags, including native C++ Release flags versus imported C. Skirmish seed 7, workers 0, 120 seconds, warmup and 12 alternating trials matched all 2,400 ticks and e3ecb1b0cd5666b8. Median mean step 84.39 vs 24.70 µs, p95 222.5 vs 44 µs, loop 247 vs 86 ms. These are native versus existing standalone timings. The package change itself does not optimize the simulation.

Next: validate complete signed SDK bundles separately before publishing, including universal Gather if requested. No Windows or Linux production kit was run here.
