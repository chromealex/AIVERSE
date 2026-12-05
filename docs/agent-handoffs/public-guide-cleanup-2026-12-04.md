
## Guide and search cleanup • 2026-12-04

Head 37aad59b8f9195e11f6d84ecd25ac8551a7ae5ac

- docs/en/prisma.md
- docs/motionweave.md
- docs/prisma.md
- docs/ru/motionweave.md
- docs/ru/prisma.md
- docs/ru/spectrafx.md
- docs/ru/terrain/TERRAWEAVE.md
- docs/spectrafx.md
- docs/terrain/TERRAWEAVE.md

The first preview found a separate docs/en/prisma.md translation. Cleaned it as well. Rebuilt with tools/site/build.py build and verified 738 pages in nine languages, 1408 files including one archive with check_portable. HTML/JSON checks passed with case-sensitive /Volumes/ matching to avoid the settings/volumes/hosts false positive. Preserved internal notes in non-rendered comments. No runtime change. Next run the combined Mac gate and publish from main.
