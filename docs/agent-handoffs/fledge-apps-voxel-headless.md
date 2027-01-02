# Explicit voxel host in headless AUTO

Base `4758bf115a`, plan `89c081f9da`, implementation and tests `9ccd22fccc`.
Last project measurement at the start of this check was 31.4% removed and 58.9% written.

## Scope

The full project includes `games/voxel-sandbox/native` before the final
`nemi_native_configure()` pass. With that same `NEMI_NATIVE_DIR`, the original
configure failed on five duplicate targets, including the game library, its
alias, registration object, tests and server. The registry now skips a directory
already included directly by this parent. Ordinary project directories still run
at the original point. Other targets continue to use their existing native code.

`apps/headless/fledge/Default.cmake` admits the explicit built-in host only
with the voxel_sandbox template and enabled voxel systems, with no custom rule
bindings. The ordinary sample pin covers all eleven files including view,
and the existing factory guard repeats it at build time. The copied-project
fixture and other templates stay ineligible. Existing host protections apply.
No new physics, session, or voxel implementation was required.

## Evidence

Run on a supported desktop with Unix Makefiles, a pinned compiler checkout,
the template package and a fresh work directory on the designated build volume.

```sh
python3 -B tests/tools/fledge_voxel_auto.py "$WORK/voxel" --full "$NEMI_FLEDGE_SOURCE" "$NEMI_TEMPLATES_DIR"
python3 -B tests/tools/fledge_headless_voxel.py "$CPP" "$FDG" "$NEMI_TEMPLATES_DIR/voxel_sandbox"
python3 -B tests/tools/fledge_headless_voxel.py "$CPP_FLOAT" "$FDG_FLOAT" "$NEMI_TEMPLATES_DIR/voxel_sandbox" --float
```

The fixture and both full configurations passed on macOS. A same-size edit with restored timestamp, changed view
header and added AI installer all failed admission and the build-time guard.
Both numeric modes, disabled host, unrelated templates, copied directory,
rule override and hot reload were checked. Full configurations had client,
server, headless and tests enabled. AUTO selected compiled Fledge program.c
without libnemi_game or libnemi_voxelgame. OFF selected main.cpp with both
libraries. Only the guard was built. The configuration checks inspect generated
link commands, with runtime parity measured independently using existing
arm64 Release binaries (float Fledge predates the city CLI merge).

For seed 1 at 200 ticks the existing differential test matched per-second
checksums, dump, saves and AI sidecars, cross-loaded saves, tested replay
interchange in fixed and cross-build rejection in float, playtest, refused
benchmarks and three COW restores. Median wall time for the whole command
with `--seed 1 --max-seconds 10 --workers 0 --quiet`, one warmup per runner,
11 samples per runner alternating order, includes startup.

| Mode | Checksum | C++ ms | Fledge ms |
| --- | --- | ---: | ---: |
| deterministic | f8aa890c3015822c | 346.90 | 336.85 |
| float | 71cdf3115b9b2281 | 349.80 | 334.59 |

Next run the merged-tree gates and repeat the factory test after any source
pin changes. The remaining C++ voxel clients and native tests are still required.
