
## Android roadmap and portable preview • 2026-12-04

Head 48df37952c7c5e8e50e81a7c212aa906fbb572f5

- docs/devlog/systems.json

Updated the Android exit description only. Galaxy A05s results cover GLES and Vulkan, including simulated wait failures. Galaxy S7 remains open. The generated preview passed for 738 pages in nine languages. Portability and private wording checks passed across 1408 files including one archive. No runtime or data format changes. Next run STRATA acceptance on the release checkout and the merged-tree Mac gate.

## Release GPU evidence • 2026-12-04

Head c2641c63ae452166852d1f3f848662a34a370986

- docs/evidence/verified-gpu-roadmap-20261204.json
- docs/evidence/verified-gpu-roadmap-20261204.log.txt
- docs/features/gpu-lod-crossfade.json
- docs/features/strata-metal-mesh.json
- docs/features/strata-two-pass-hiz.json

Metal fade, two-pass Hi-Z and two 44-frame mesh variants passed on M3 Ultra. Vulkan fade, two-pass Hi-Z, backend and indexed comparisons passed on Galaxy A05s. Rebuilt editor and MCP against identical source, ran STRATA editor and cooking MCP successfully. Each of the three ready checks and strict compliance passed. No runtime or asset changes. Next verify the exact squash tree on Mac and publish.
