# SPLAT: skip empty arrays when reading legacy SPZ

Base: main at 384c1f8365. Branch `fix/splat-spz-empty-memcpy`, code commit d0229aaf7b.

## Problem

`readLegacy` in `engine/render/splat/SplatSpz.cpp` copies each packed array with `std::memcpy(v->data(), ..., v->size())`. At SH degree 0 the SH array is empty, its `data()` may be null, and `memcpy` with a null pointer is undefined behaviour even for zero bytes. UBSan in the Linux clang sanitize job reports it from `tests/render/splat_import.cpp` (`testSpz`):

```
engine/render/splat/SplatSpz.cpp:105:21: runtime error: null pointer passed as argument 1, which is declared to never be null
```

## Change

The loop skips empty arrays before the truncation check and the copy. Decoded data is unchanged.

Other copies checked in `engine/render/splat/`:
- `readNgsp` (SPZ v4) already keeps only non-empty destinations before `ZSTD_decompress`.
- The remaining `memcpy` calls in `SplatSpz.cpp`, `SplatImport.cpp` (PLY scalar reads), `SplatProject.h`, `SplatRender.h` and `SplatRenderer.h` copy into fixed-size scalars or arrays, never into a possibly empty vector.

## Verification

- Test: `testSpz` already decodes legacy SPZ v2 and v3 at SH degree 0; this is the regression case and a comment now marks it. No new test case.
- Windows MSVC Debug, target `aiverse_splat_import_tests`: `ctest -R ^splat_import$` passes (`1/1 Test #60: splat_import ... Passed`); the executable prints `splat_import: ok`.
- Before the fix: fork verify run https://github.com/VirtualMaestro/AIVERSE/actions/runs/49121299286, job "Linux x64 clang" (sanitize), fails with the UBSan error above.
- After the fix: fork verify run https://github.com/VirtualMaestro/AIVERSE/actions/runs/49135234432 (sanitize=address, ASan+UBSan), Linux clang and gcc: `splat_import` passes on both, no UBSan report.

## Not run

- macOS and the Mac quick gate.

## Next step

Review and squash into main.

## Mac integration for 4.1.0, PR #563

Branch `feature/aiv564_release41`, tested commit `538dcc150917ab91fc59c9a988051171746fe2f0`.
Scope: engine/render/splat/SplatSpz.cpp, tests/render/splat_import.cpp, docs/agents/feature-policy.json. Regenerated `docs/devlog/live/site.json` from the combined roadmap.
No public API or save format changes.

Command: `bash -ec "$B/aiverse_splat_import_tests" && "$B/aiverse_modeling_edges_tests"`.
macOS arm64 Debug: splat_import and modeling_edges passed. The import matrix covers 40 splats per case, SPZ v2, v3 and v4 at degrees 0, 2 and 3. No GPU backend or mobile build tested here.
Evidence: `docs/evidence/pr563-mac-41.json`. Next: strict compliance and Mac quick on the final combined tree before publication.
