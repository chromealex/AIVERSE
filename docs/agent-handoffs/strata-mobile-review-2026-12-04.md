# Integrated lighting verification, 2026-12-04

Head 3cefd000fc3ad9fb97b7aadbb0853222de0cb618, merge 672399e4e154d35084f4da71280fae782349f98f.
Changes in docs/strata.md, docs/devlog/systems.json, docs/evidence/strata-mobile-galaxy-20261204.json,
both STRATA feature manifests and docs/evidence/strata-mobile-light-20261204.{json,log.txt}.
The two Android runs used 32394a90a7b1694433dc00c8a526f9dd7311f33d, prior to the independent
Metal and GLSL indirect diffuse injection fix. The measured GLES path uses no such output.
With identical inputs the specialized and reference draws used separate cleared RGBA8
targets at frames 350 and 950. 24 and 31 pairs matched with zero GL errors. Performance
runs excluded readbacks. Initial windows 24.1 and 27.8 fps, then 32.3 and 32.2 fps.
Merged shader and archive checks, 310 skills and 123 site entries passed as recorded.
No data format or settings change. Next validate both manifests and run the merged-tree Mac
quick suite. Sustained 30 fps and isolated peak memory remain open.
