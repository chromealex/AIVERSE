# fledge-apps, stage 41: the report of a build

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-cell-rows.md, target `6.0.0`.

`build_report.fdg` (`BuildReport.h`) of `apps/editor/fledge` writes what a build says about its pack: the text about the atlas and the parts
to download, and `size-report.json` for the Build window. `AtlasStats::toJson` and `report` (also of `assetpipe`) and `nemibuild` use it.
`engine/fledge/amounts.fdg` has the sizes of `pack_file.fdg` and the decimals of `telemetry.fdg`, moved without a change, so that both
libraries share them.

Old and new code: 30 000 made-up builds, texts and documents, 0 differences. A document for 20 000 files: 12.9 -> 12.7 ms.

Run here: tests/fledge/editor_build_report.cpp by hand, `main.cpp` of nemibuild only for its syntax. Not run on this commit: the full
build, nemi_tests, a build of a real game.

Next step: heights and corners of `MapDoc`, `LocalizationOps`.
