# Renderer3D Metal scene A/B/A — 2026-12-04

Benchmark commit `42ea8d32bcf8b76c615256aa29ac8018ee432b7e` on `codex/strata-hiz`, based on `4d8aaf49d1d2ea51034554fd1f007cf45e8de0a2`. Changes are confined to `tests/render/metal_hiz_scene.mm` and `tools/strata/metal-hiz-scene.py`. No runtime or CMake changes.

## Reproduction

Build `aiverse_strata_metal_portable_parity` in a matching arm64 Release Make tree on external drive. Use exactly the same ABI for headers and linked objects. The script only reads the link recipe, objects and libraries. It writes its own test binary and frames to the output directory. Set `B` to that build and `OUT` to an isolated external drive directory.

```sh
/opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$B" --mode hiz --rounds 3 --out "$OUT/hiz"
/opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$B" --mode mesh --segments 16 --rounds 1 --out "$OUT/mesh16"
/opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$B" --mode mesh --segments 16 --rounds 1 --unmerged --out "$OUT/leaves"
/opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$B" --mode mesh --segments 32 --rounds 3 --out "$OUT/mesh32"
```

Offscreen 960×540 Apple M3 Ultra. Renderer3D draws a 32×18×3 grid of 1,728 tessellated relief tiles behind seven walls. A moving camera reveals tiles through gaps. Each leg starts a new renderer, warms 64 frames, times 96 queued frames, then measures 24 serialized GPU samples with full idle boundaries. CPU encoding excludes the frame semaphore. Wall time includes queue backpressure and final drain. Queued GPU command intervals can overlap, so isolated GPU medians and wall time answer different questions. Sixteen extra matching camera poses are read back without timing, with exact RGBA comparison against the first A. All 16 must match and significant motion is required. Mesh legs use separate processes with `AIVERSE_METAL_MESH=off`, variable absent, then off. The archive round trip and full-detail alias preparation occur before measurement.

## Hi-Z results on 4d8aaf49d

Three rounds on matching build objects copied to `$BUILD_VOLUME/AIVERSE-builds/strata-hiz/baseline`. Medians across three legs of each kind, 3,538,958 source triangles. Log `$BUILD_VOLUME/AIVERSE-builds/strata-hiz/hiz-final.log`.

| Metric | A off | B on | A off |
|---|---:|---:|---:|
| CPU encode median, ms | 1.0289 | 1.5636 | 1.0600 |
| Isolated GPU median, ms | 2.0403 | 1.4093 | 1.5836 |
| Queued GPU median, ms | 2.9584 | 1.3613 | 1.7909 |
| Wall ms/frame | 1.4705 | 1.6816 | 1.1939 |
| GPU commands and Hi-Z, known bytes | 1,020,264 | 9,172,120 | 1,020,264 |
| Renderer known bytes | 3,988,008 | 12,139,864 | 3,988,008 |
| Main indirect slots | 1,735 | 1,735 | 1,735 |
| Replayed slots | 0 | 1,735 | 0 |

All nine legs had zero different pixels against their own first A. Each leg had 2,729,322 changed pixels across adjacent captures. The saved PPM SHA-256 prefix was `3e58ee41a50f5ab9a325` for A/B/A. The extra 8,151,856 known bytes are the two command buffers and active min/max pyramid. These are owner estimates, not physical GPU allocation or process RSS. GPU intervals fell while CPU submission and end-to-end wall cost increased. Baseline drift is appreciable. This workload does not justify global enablement.

## Mesh pre-integration findings

Additional smoke probes used a matched snapshot of the integrator's five modified ABI headers and object files before the DFS packing fix. The engine patch SHA-256 at snapshot time was `a45c644adf4e8a503bd2884843d4433f67a50e7a65514b77e2c9fc87bbe1d02c`. These results are not evidence for the later integrated commit. The temporary compiler overlay selected those headers, with binaries isolated under external drive's `strata-hiz/cooked` directory. One A/B/A per row, 884,750 source triangles.

| 16 subdivisions | Table draws in B | Isolated GPU A/B/A, ms | Wall A/B/A, ms | Different pixels |
|---|---:|---|---|---:|
| Compacted | 1,728 / 1,728 | 0.7693 / 1.0995 / 0.7798 | 0.8676 / 1.3706 / 0.8724 | 0 |
| Per leaf | 13,824 / 13,824 | 1.3574 / 3.5197 / 2.1675 | 6.4895 / 11.5559 / 7.0741 | 0 |

The eight-leaf fixture added 9,292 bytes of GPU table data. Matching PPM SHA-256 prefix `b6de33ff682cb99fe574`. Logs are `mesh-16.log` and `mesh-new.log` under `$BUILD_VOLUME/AIVERSE-builds/strata-hiz`. The older 32-subdivision compacted cut selected the generic mesh fallback for all 1,728 draws. Strict checking caught the missing table route, prompting the DFS packing change. Next, the integrator should rerun strict mesh32 and Hi-Z on the latest integrated ABI. No broad performance claim, full Mac quick gate or non-Metal acceptance here.
