# Mixed table constructors in NativeLua hooks

Base `12c3713755`. Implementation `8e1a89c948`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

The extended parser accepts positional fields, name assignments, computed keys, commas and semicolons in one constructor. A wholly positional list keeps its compact node. The strict single-tick parser is unchanged.

Compared Lua 5.4 `third_party/lua/lparser.c` recfield, closelistfield, lastlistfield, the LFIELDS_PER_FLUSH constant in lopcodes.h, OP_SETLIST in lvm.c and luaH_getn in ltable.c. In the linked implementation the explicit fields take effect immediately. The pending positional writes occur after each group of 50 and at the end. The final unparenthesized positional call or varargs may contribute several values. File-level pure table arguments and hook-time expressions use the same mixed constructor helper. The length calculation starts from the positional allocation including trailing nils and uses the native boundary search on sparse keys.

`engine/game/NativeLua.cpp` uses lua_rawlen before requiring every element of s.a to be an integer. The Fledge store likewise rejects holes inside the selected boundary before replacing a previous row. The importer does not reproduce Lua's allocator or runtime rehash history after arbitrary edits. Keep the native path for unsupported keys, metamethods and general Lua execution.

## Results

The existing C++ Income runner used the exact GOOD and BAD sources, rules and map from `tests/fledge/modules/twin_constructors_test.fdg` with --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5. Both returned firstDivergence -1. GOOD produced five lines, including evaluation trace 1234567, sparse lengths 4, 4 and 2, and the 51-field result 51, 1, 72, 51. BAD stopped the attempted array write at index 2 on line 4 and reported one error. The Fledge test checks those same outputs and the rejection without replacing an earlier state row.

Pinned Fledge 1.0.0 (7e23e18aa9) passed the four new tests in both fixed and float modes. The subsequent combined regression imported twin_constructors, twin_array_copy, twin_bridge, twin_ieee_constants, twin_ieee, twin_map, twin_multiple, twin_varargs, twin_pairs, twin_ipairs, twin_base, twin_syntax, twin_keys and twin_scope. It passed 70/70 fixed and 70/70 float. JSON, path scan and diff checks passed. No C++ source, generated code or kit was changed. Regenerate local kits using the new sources at integration.
