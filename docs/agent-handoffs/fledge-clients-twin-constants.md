# Immutable file constants in native twins

Implementation a3defc695d.

Base `5239469c2b`. Last full branch measurement before the stage was 31.3% switched and 57.5% written. This stage leaves the Ready list unchanged.

Compared top-level restrictions in `engine/game/NativeLua.cpp`, the raw fixed bindings of `engine/game/Script.cpp` and `getlocalattribute` and `localstat` in the bundled Lua parser. NativeLua hides world APIs during loading and makes them available to installed hooks.

`engine/fledge/game/twin_syntax.fdg` accepts a single named scalar declaration at a time, including local bindings with Lua's `<const>` attribute. `engine/fledge/game/twin_tick.fdg` computes the values in declaration order during preparation, before a hook can run. Expressions use existing integer operators, short-circuit evaluation and raw fixed conversions. They cannot read the world. File locals are available only after declaration. Hooks may resolve globals declared later in the chunk. A parameter or ordinary local can shadow a file constant and change without modifying the shared value.

This subset rejects reassignment of file constants, duplicate declarations, mutable tables and user function calls in initializers. The original host permits a broader top-level chunk. Arbitrary assignments and mutable upvalues would require a persistence and replay policy. Multiple bindings per statement remain outside this stage.

`tests/fledge/modules/twin_constants_test.fdg` passed 6/6 in fixed and 6/6 in float. It includes a comparison of the original Pulse v2 and a version with extracted string keys for 22 ticks. Two former blanket rejections of trailing declarations in `twin_file_test.fdg` and `twin_syntax_test.fdg` now exercise a world query and a missing initializer. The single-tick parser still rejects file declarations.

A temporary build of the bundled Lua 5.4.7 with `LuaCtx.noFloats=1` passed five checks from the same sources. The fixed round trip used stand-ins for raw Q16 values and Pulse used an injected clock. The full engine and applications were not built.

Fixed regressions passed 47/47 across file and local functions, syntax, integer arithmetic, ticks, ipairs, commands and computed keys. The pinned compiler also accepted `game/twin_tick.fdg` with `fledge check`.
