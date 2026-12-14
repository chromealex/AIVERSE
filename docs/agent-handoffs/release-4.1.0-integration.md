# AIVERSE 4.1.0

User go-ahead 2026-12-14 07:49 UTC (via the coordinator): bump to 4.1.0 and tag `v4.1.0` once main CI, the perf
baseline on the own Mac and the merged-tree Mac quick gate are green. All 4.1.0 feature items were done by then
(project file release-4.1.0/tag-blockers.md).

Release commit (branch claude/release-410, squashed into main): CMakeLists.txt declares 4.1.0; releases.json entry
4.1.0 (ru + en, `commit` = the gated main candidate), `next` = 4.2.0, `later` empty; README badge, AGENTS.md,
release-site.md and contracts index lines; roadmap build/engine-release-410 done; manifest
docs/features/engine-release-410.json. Notes draft kept in project file release-4.1.0/releases-entry-4.1.0.json.

Next: tag `v4.1.0` on the release commit (the cloud container cannot push tags: the Mac does it), release.yml
builds every platform and publishes the GitHub release and the `builds` branch; then roadmap
build/release-packages-all-platforms done, devlog entry, `tools/site/build.py feed`, Site check.
