# The fx constructor and simulation methods in Lua twins

Implementation b9bc5d7772.

Base `ba0ad7807e`. The last branch measurement before the stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `openFx`, `fxCall`, `fxNew`, `argInt` and the fx functions in `engine/game/Script.cpp` with decimal parsing in `engine/core/Fixed.cpp`. The simulation API exposes a callable fx table, ONE_RAW and the same methods through the userdata metatable. Calling fx.num raises an error in simulation even when simulation values are doubles.

`engine/fledge/game/lua_tokens.fdg` recognizes the method separator in extended mode. `twin_syntax.fdg` accepts calls and method chains for the fx functions. `twin_tick.fdg` evaluates each receiver once and shares numeric dispatch between immutable file expressions and live hooks. It uses the existing real decimal reader, handles the uppermost representable Q16 unit and honors the C-string boundary for decimal input. The implementation covers new, raw, rawof, sqrt, abs, min, max, floor, ceil, round, int, is, lerp and the simulation rejection of num. Integer conversion truncates toward zero. Rounding adds one half and floors, including negative ties.

The pinned compiler accepted `game/twin_tick.fdg`. The interpreter passed `tests/fledge/modules/twin_fx_api_test.fdg` 5/5 in fixed and 5/5 in float. A temporary C++ probe linked the bundled Lua 5.4.7 with `Fixed.cpp` and the original constructor, conversion and arithmetic function bodies from `Script.cpp`. It registered the fx table and metatable on a simulation VM fixture. Both modes passed three execution scenarios, twelve runtime rejection checks and two decimal boundary checks. No full application was built.

Existing fixed suites passed 90/90, including 85 twin checks and five shared lexer tests.

The strict tick parser keeps its original grammar. The extended parser still requires one syntactic argument for fx.raw and fx.rawof. Passing the fx table or its functions as first-class values and converting fx to text remain outside this stage. A next step is to compare fxText, fxToString and fxConcat against the real Lua bindings.
