# Lab script order and project VM parity

Base a02abb8cbf. Registration 989a575cf8. Test aa59eb8d4d following
project changes e2f088856d and ef2955d501.

The 32-test desktop selection initially passed 29 tests. The built-in,
composed and mapped Lua Lab tests expected a rejection after swapping
abilities.lua and fire.lua. The original C++ host runs this sequence.
headless_rules.select_binding declines the reordered list, then the
project VM can now run it with the original helper. The pinned source
and explicit ordered binding checks still apply.

Compared arm64 deterministic Release with 257968fad3 in
tests/tools/fledge_headless_binding.py, passing both executables and
--builtin for plain, --composed and --mapped inputs. All three matched
the original 200 ticks and then the reordered 1220 ticks, 51 commands,
checksum 2290a2b443187496. Checkpoint logs, save files and bot sidecars
were byte-identical. Both hosts replayed and resumed the other's files.
An unsupported coroutine constructor still failed. The three CTests
passed on rerun. Two retained explicitly compiled Lab binaries (mapped
and composed) also rejected reordering. The float C-only suite passed
17/17 and the standard deterministic checksums matched all 108 rows.

For the plain reordered game at 61 seconds, seed 1 and one worker,
headless_speed.py measured eight alternating Release pairs. Median loop
time fell from 251 to 164.5 ms, mean tick time across the median sample
from 188.6 to 118.7 microseconds. The median p95 increased from 437.5 to
613.5 microseconds. Investigate periodic project callbacks before claiming
tail-latency parity. Keep the existing compiled binding for unchanged Lab.
