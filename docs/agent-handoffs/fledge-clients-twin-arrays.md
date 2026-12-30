# Native twin array syntax

Implementation 8b04dbbabf.

Base `e0e8b6bbf1`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared `engine/game/NativeLua.h` and the key, scalar and array accessors
in `engine/game/NativeLua.cpp:29–92`. Array reads return a one-based table
copy or nil. Only assigning the whole table back changes NativeState.
Nil erases a key. The native writer checks that the assigned value is a
table of integers at execution, with a limit of 1,048,576 entries.

`engine/fledge/game/twin_syntax.fdg` shares static key parsing between
`s.v` and `s.a`. The latter produces `array`, `size`, `item` or `store`
with the key in text. The only argument of item or store is the original
index or assigned expression. The parser leaves one-based indexing and
type checks to the evaluator. Empty `list` and `nil` are distinct.
The subset excludes indexed writes, computed state keys, chained indices
and keyed table constructors. The source, token, key and depth limits
still apply, including nested constructor and index expressions.

Pinned `fledge check` passed on `tests/fledge/modules/twin_syntax_test.fdg`.
`fledge test --interpret --filter "twin syntax"` passed 8/8 fixed and
8/8 float. The previous syntax rejection of `s.a.x=4` moved to a test
of the store tree because invalid value types now belong to evaluation.
Additional coverage includes array copies, both key forms, length,
index arithmetic, nil, list expressions, trailing commas and malformed
or excessive inputs. No runtime execution of the parsed arrays or native
build here. Next verify evaluator behavior and array persistence against
the native accessors.
