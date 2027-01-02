# Serial generator and scratch space

Implementation 0f38aac243.

Base 3e9d8475e2. Progress 31.4% switched, 58.5% written.

The first serial nemi_game_fdg generation stopped when a compiler
stub could not create its temporary object. The OS reported the
failure as clang failed and No space left on device. Existing logic
handled the Rust errno form only. The native stage now gives both
forms one retry in serial mode with the same private cache. Other
failures still stop immediately. No changes to the output format,
compiler pin, output location or build volume.

tests/tools/fledge_generation_order.py passed for both schedules,
one successful retry, a repeated failure, unrelated output and a
non-compiler space diagnostic. With the pinned release compiler,
generate.py nemi_game_fdg completed both numeric variants after
one retry per variant. No generated header or version change.
Next verify the native consumer and regenerate all libraries on land.
