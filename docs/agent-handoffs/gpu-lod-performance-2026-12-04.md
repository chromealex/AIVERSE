# Metal GPU LOD and combined replay performance

Stage 5e06aa42e7d15e4f876bb02c0da5900c168ebd61, based on e1c06b932
after merging 111013cd2. Changes limited to tests/render/metal_hiz_scene.mm
and tools/strata/metal-hiz-scene.py. No renderer changes.

## Reproduction

Use a matching arm64 Release Make tree on external drive after building
aiverse_strata_metal_portable_parity. The script reads its object files and
link recipe and compiles only the benchmark. Set L to the build directory
and B to the isolated benchmark directory on external drive.

~~~sh
/opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$L" --mode lod --segments 32 --rounds 1 --out "$B/scene"
/opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$L" --mode lod-hiz --segments 32 --rounds 1 --out "$B/scene"
~~~

Each leg uses Renderer3D at 960 x 540, 1,728 rigid relief tiles with two
index grids sharing vertices, 7 walls, 64 warmups, 96 queued and 24 isolated
timed frames. Camera motion and distance exercise transitions around 35 px.
A uses CPU LOD, B GPU-authored indirect LOD, A CPU LOD again. The second
mode adds two-pass Hi-Z only in B. Mesh shaders, encoded ICB, automatic
batch selection, CPU MDI, instancing and shadows are off in these comparisons.

## Smoke results

Apple M3 Ultra, one round per mode. The portable parity target was complete
but unrelated editor targets were still compiling during these smoke runs.
No isolated three-round rerun. Timings are observations under contention,
not acceptance numbers. Logs under $BUILD_VOLUME/AIVERSE-builds/strata-gpu-fades
are lod-run.log (isolated LOD, before adding combined mode) and lod-hiz-run.log
(combined, final source). Each log reports 16 exact RGBA captures matching
its own A on both B and A, 2,921,076 changed pixels across consecutive poses,
up to 3,034 GPU LOD candidates and 1,306 simultaneous CPU fallback fades.
All 120 timed frames had transitions. The original assertion expecting
3,463 replay slots on every frame rejected a 3,462-slot frame when frustum
membership changed. Combined mode now checks one to two slots per submitted
item and exactly two draw calls per slot on every timed frame.

| Mode | CPU encode p50 A/B/A ms | Isolated GPU p50 A/B/A ms | Wall ms per frame A/B/A |
|---|---|---|---|
| LOD | 1.2910 / 1.7498 / 1.2819 | 1.8042 / 1.6976 / 1.7266 | 1.4599 / 1.8403 / 1.5201 |
| LOD with Hi-Z | 1.3221 / 2.6866 / 1.2465 | 2.3321 / 1.6774 / 2.2550 | 1.7362 / 2.9202 / 1.6513 |

Median main draws were 2,471 for CPU, 3,463 for GPU LOD and 6,926 with
Hi-Z (3,463 replay slots). Additional known command and pyramid bytes were
2,036,328 and 10,188,184 respectively. Both B legs cost more wall time.
Repeat on an idle host with three rounds, then evaluate batching and
dispatch overhead. No full quick gate or other backend testing in this stage.
