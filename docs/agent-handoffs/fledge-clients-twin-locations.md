# Source positions for imported Lua hook failures

Implementation 0b27f3cdff.

Follows `4cdeac7500`. Progress before integration was 31.3% switched and
57.7% written.

## Reference

NativeLua.cpp loads a chunk named after its module. Script.cpp loadChunk
prefixes its name with @. Lua lobject.c luaO_chunkid keeps the last 56
bytes with a leading ellipsis for names exceeding 59 bytes. NativeLua
Scope::run forwards the protected call error and report includes its hook
name, counts each occurrence and deduplicates the complete message.

The lexer now keeps one physical line number per token, including EOF.
Locations account for skipped comments, long strings and both CRLF and
LFCR pairs. Token limits remain 1024 for the strict parser and 4096 for
extended hooks. Calls retain their starting line and stores take the
line after evaluating the RHS, matching lparser.c and the observed Lua
runtime. The evaluator preserves the innermost failed operation and
restores the parent line on a successful expression. Named modules pass
the resulting diagnostic to both stderr and the parity report. Unnamed
standalone evaluators do not invent a filename. No line information goes
into the NativeState archive or game checksum.

## Checks

Ran the existing C++ headless executable with MAP, RULES and SOURCE in
twin_locations_test, --lua-twin-parity --require-twins --seed 37
--twin-ticks 5. C++ reported five intentional failures, firstDivergence -1
and last error `tick: income.twin.lua:21: nope`. The two identical
messages on lines 4 and 15 both reached stderr. The invalid assignment
reported line 13 and the empty random interval reported line 19.

The first interpreter run passed fixed and hit an unrelated mid-edit
actor_run type mismatch on float. Repeated after the actor owner corrected
its registration. The pinned interpreter passed twin_locations 2/2 in
fixed and 2/2 in float, matching the five stderr lines and parity result
in both modes. Fixed regressions passed twin_identity 4/4,
twin_syntax 12/12, twin_bridge 4/4 and the runtime failures filter in
headless_twins 1/1. No native build was performed.

## Remaining

Only runtime diagnostic locations for accepted source are covered here.
Parser errors still identify importer tokens, and unsupported Lua input,
resource limits and alternate VM diagnostics can differ. Keep the original
NativeLua files pending.
