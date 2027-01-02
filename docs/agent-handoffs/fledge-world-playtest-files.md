# Playtest map names and report files

Implementation 62dbf713ad.

Base `fdf0e00aaa`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`apps/headless/main.cpp` uses filesystem::relative for both the generation
template and the map field of a playtest run. A request saved beside a
recording outside the project therefore needs parent components in its
report name. `engine/fledge/game/headless_generate.fdg` resolves the two
paths and compares whole components, falling back to lexical normalization
for names supplied by in-memory readers. A different drive has no relative
name. Replay paths and the source request on disk retain their original
locations.

`engine/fledge/game/headless_playtest.fdg` now uses that same helper.
It also preserves the two-space Json::dump default for run, summary and
softlock documents. The sorted report reader reports the file that could
not be opened or parsed, following Json::parseFile in engine/data/Json.cpp.

## Checks

Before the fix, a path through the project parent left an extra
`../demo/` in the generation request. The pinned interpreter passed 3/3
fixed and 3/3 float for the playtest files filter in
`tests/fledge/modules/headless_playtest_files_test.fdg`. The cases cover
a generated request, sibling paths, the real planet-demo files, sorted
failure diagnostics, summary serialization and HTML and Markdown output.
The existing generated headless request, export and replay test passed
1/1 fixed.

No native rebuild, Windows filesystem check or compiled driver run here.
Next compare a generated run saved outside the project with both binaries.
