# NativeLua hook redefinitions at file scope

Implementation 11ef8711f4.

Base `28544c3ddb`. Branch progress before landing was 31.3% switched
and 57.7% written.

## Reference

`engine/game/NativeLua.cpp` loads and executes the whole file before
looking up retired globals and then the four current callbacks. The last
binding wins. A nil callback retains the compiled implementation. A retired
name is an error only if its final value is a function. Lua evaluates
parallel RHS expressions before committing stores in reverse order.

Ran the existing C++ genres-native headless with MAP and RULES from
`twin_redefine_test.fdg`, replacing `native/income.twin.lua` between cases,
with `--lua-twin-parity --require-twins --seed 37 --twin-ticks 2`.
Across 16 runs, seven succeeded with firstDivergence -1. Those included
an overwritten error followed by the payout, a removed filter without
a command mask, two replacements for damage, nil fallback and repeated
targets. Six sources were refused for invalid type, an initializer
division by zero, a retired function, malformed syntax or a float.
Three deliberately empty or failing final ticks diverged at tick one.
Only the final error ran, once, at income.twin.lua line 1.
`tick,tick=nil,false` succeeded and `tick,tick=false,nil` was refused.

## Fledge

`game/twin_syntax.fdg` records each hook body with the declaration count
at its definition. Overwritten scalar and retired declarations keep
unspellable private keys until their initializers have been checked.
`game/twin_tick.fdg` validates discarded bodies in source order using a
shared advancing scope. Only final globals participate in admission.
The direct syntax.hooks interface retains its strict single-definition
contract. The match test covers refusal without loss of the active twin,
lexical capture, save/restore, error ownership and two income ticks.

All new work occurs before installation. After initializer evaluation,
the importer removes hidden slots and adjusts lexical offsets once.
The structural regression compares a replacement with an ordinary
assignment and checks three remaining declarations and two visible locals.
It does not measure wall time. No tick, command or closure execution
loop changed. The end-to-end Release timing comparison is separate.

Pinned Fledge check passed for twin_hook. The interpreter passed
twin_redefine 4/4 fixed and 4/4 float after slot compaction. Before
compaction, fixed regressions passed twin_admission 3/3, twin_file 5/5
and twin_syntax 12/12. Manifest JSON and the changed-file privacy scan
passed. No native build was started for these checks.

## Remaining

Only the imported dialect is supported. General mutable globals, aliases
of callback values and arbitrary Lua chunk execution remain outside the
importer. Invalid references in unused bodies still fail the importer's
static checks even where Lua would defer the error. Syntax diagnostics
for malformed expressions can differ from Lua. No C++ file moves to Ready.
