# NativeLua table.sort

Base `a9193ba27a`. Implementation `c50dd4393c`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

The simulation VM opened by NativeLua.cpp and Script.cpp uses the Lua table library. Compared sort, sort_comp, auxsort, partition and set2 in third_party/lua/ltablib.c. The override in third_party/lua/nemi_luaconf.h always returns zero for l_randomizePivot, so the pivot stays at the midpoint even after a large imbalance.

engine/fledge/game/twin_sort.fdg uses the sequence library's live reads and writes. It preserves operand order, the two partition sentinels, the order of smaller-side recursion and the observable order for equal keys. It checks comparison and call budgets. twin_syntax.fdg and twin_tick.fdg handle function literals passed as arguments and string ordering. The comparator gets two arguments and only its first result is tested for Lua truth.

## Evidence

The C++ Income executable and a separate Fledge headless build ran tests/fledge/modules/twin_sort_test.fdg GOOD and BAD using twin_loop_fixture. Both matched all four output lines, including a 27-comparison trace and equal-key permutation 86423751. Both returned one diagnostic per tick for five failing cases. Two VM type comparisons omitted a location, the other three included source lines. Both had firstDivergence -1.

The Income project used examples/native/income/income.twin.lua with --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 420. The edit saved game.players() as roster and invoked table.sort(roster,function(a,b) return a>b end) before ipairs. The earlier sequence-stage host rejected this edit at token 60. C++ and the updated host completed 420 ticks with firstDivergence -1.

| x86_64 runner | Original ms | Edited ms |
| --- | ---: | ---: |
| Native C++ Income | 1183.04 | 1187.14 |
| Fledge sequence stage | 32.08 | rejected |
| Fledge sort stage | 33.33 | 35.27 |

Times are whole-process medians of three launches after one warmup, with the C++ runner's own build settings. Both Fledge builds used isolated build_battle.py headless exports and the same Mac Debug C flags and runtime objects. A longer paired baseline alternated the two Fledge binaries at 4200 ticks of the unchanged script. After warmup, nine samples each had medians of 200.97 ms before and 196.86 ms after. This is a startup-inclusive smoke measurement across revisions, not a VM microbenchmark.

Pinned Fledge 1.0.0 (7e23e18aa9) passed 229/229 fixed and 229/229 float across all 53 twin_*_test.fdg modules. Only test names in temporary copies received a common filter prefix. The repository fixtures and test bodies were unchanged. JSON, privacy and diff checks passed.

No generated sources or binaries entered Git. Regenerate local kits at integration. General __lt metamethods, arbitrary userdata and non-C collation remain outside this stage. Existing call and instruction limits apply.
