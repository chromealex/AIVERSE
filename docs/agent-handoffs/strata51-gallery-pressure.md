# Compact STRATA scene pressure on Metal

Code dba19976ab6db9ac425c6681a5e7ab571806ecb6 on codex/strata-budget-510
from 16a91f03b481ae200ec13ceb3d7c1fbc4f826fca. The [report](../evidence/strata-budget-510.json)
and [log](../evidence/strata-budget-510.log.txt) cover the Release x86_64
runner on Apple M3 Ultra. No runtime changes. Other CPU tests ran on
the machine. The numbers characterize the tested configuration.

Configure a separate Release tree in $B/mac with tests and
AIVERSE_STRATA_METAL_GPU_TESTS enabled. Build aiverse_strata_metal_mesh_pages,
aiverse_strata_disk_pages_tests and aiverse_strata_index_residency_tests.
Set TMPDIR to a dedicated scratch directory on the build volume.
Run the command below without the Metal debug layer for timing.

```sh
python3.12 -B tests/render/strata_metal_orbit.py "$B/mac/aiverse_strata_metal_mesh_pages"
```

The Python driver checks the demo GLB digest and launches the optional
path in tests/render/strata_metal_mesh_pages.mm three times.
tests/render/strata_metal_orbit.inc loads the original sculpt using the
engine GLB importer. The initial unmodified per-corner attributes yielded
369 pinned roots and no refinement. A 512 KiB allocation could not stage
them. The final depth and coverage pass shares only identical positions
and retains the original triangle winding. A single sculpture fit below
the smallest scene budget. The measured scene bakes nine copies into one
rigid source, with 69,624 triangles and 34,812 vertices across 1,308 nodes
including 14 pinned roots. The compact archive occupies 1,553,814 bytes.
An overlapping Ninja attempt during setup was interrupted. The isolated
target rebuild completed before measurement.

SceneStaging, DiskIndexPages and PortableSource drive both passes. Each
orbit has 240 serialized frames at 960×540 with four near/far cycles,
a 0.65 pixel error threshold and the same 8 MiB index arena. Timings
include demand collection, residency, selection, indexed Metal drawing
and waiting for frame completion. They exclude import and archive setup.
Every twentieth frame additionally checks nonempty, non-full coverage
via GPU readback. This is a geometry pass without material shading, not
an end-to-end client frame or a peak process memory measurement.

| Vertex cap | Peak live VB bytes | Peak live IB bytes | Evictions | p50 ms | p95 ms | Maximum ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 8 MiB | 6,988,500 | 1,433,232 | 2,332–2,336 | 8.425–8.454 | 9.457–9.637 | 24.202 |
| 1 MiB | 1,044,540 | 215,580 | 246 | 8.441–8.489 | 9.623–9.865 | 19.031 |

At 1 MiB the renderer deferred 91,868–91,872 requests per orbit and
submitted about 3.04 million triangles compared with 10.15 million at
8 MiB. The smaller cap reduces detail. No failed transfers, disk failures
or budget overruns occurred over 1,440 frames. All 72 sampled images
passed coverage checks. These are not visual quality equivalence checks.

Three CTests passed with MTL_DEBUG_LAYER=1, including the original
64-frame compact raster comparison. Native Vulkan hardware, Studio
visual acceptance and publication remain separate. The previous Studio
and MCP reports remain historical evidence. Run Mac quick on integration.

The readiness audit on 1e91fc3a3e454716c06bad03f8c6bea068107c6d
flagged a post-test edit to docs/agents/strata.md. Retained the original
stage 5 note exactly as tested. This handoff supersedes that stage's
pending orbit note for the physical Metal geometry pass.
