# Reject an unknown module before writing a generated replay map

Implementation 3a615df101.

Follows `cd4d6ac043`. Branch progress before landing was 31.3% switched
and 57.7% written.

## Native comparison

apps/headless/main.cpp selects report, actor, parity and replay modes
before normal play. In play, makeModule rejects unknown module names
before generation reads the template, parses parameters or opens the
map beside a recording. The previous headless_cli called generate.stage
before headless_project._wish performed this validation.

Used the existing mac and headless-build executables and a temporary
project with game.json naming module invalid and a valid map.json.
Prepopulated rep.map.json with old-map. With --project . --generate
isles --record rep --max-seconds 0 both binaries returned 2 and reported
`error: unknown module invalid`. Only the previous Fledge binary
overwrote rep.map.json. The same occurred with --softlock s and
--playtest p. With --gen-params '[]..' it reported a JSON error instead
of the native module error. The C++ executable also rejected the module
before opening a missing explicit map.

Report-only, desync diff, replay and conflicting restore options left the
file untouched in both binaries. A missing second --desync-diff argument
returned 2 with no text in C++.

## Change and scope

headless_project.source now checks the same module contract as _wish
before generation can observe a map or write a request. Ordinary project
preparation also rejects the module before resolving a missing map name.
The CLI still dispatches higher priority modes first. Both game and voxel
are accepted and omitting module still selects game. Later failures in a
valid module can still leave generation output, matching the C++ order.
The test records reads, writes, exit codes and both output channels in
memory and covers preservation of an existing sidecar. No CMake build
was started for this change.

## Checks

The pinned interpreter passed headless_generation_guard 3/3 fixed and
3/3 float. Fixed regressions passed headless_project 5/5 and the
generated headless request, export and replay case 1/1. Binary comparisons
above describe the original behavior before this change.
