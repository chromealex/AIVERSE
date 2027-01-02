# Hash sections and optional values for replay diagnosis

Implementation 67a2917b82.

Base `c9b99ea0be`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`engine/core/Hash.h` closes each accepted mark, resets the label there and
keeps one label dictionary for the pass. It also emits an initial (start)
section for bytes preceding the first mark. The previous headless reader
discarded those bytes and all component labels. The collector in
`engine/fledge/game/hash_sections.fdg` now consumes the trusted digest
stream, reuses digest._fold for ordered fields and returns the shared
desync codec's parts, labels and values. Integer widths, signed extension,
the Q16 and double scalar kinds, and byte lengths follow the native
primitive methods. A string's independent value hash omits its length
while the section hash still includes the length.

`engine/fledge/game/headless_desync.fdg` now exposes capture with
with_values matching captureDesyncFromReplay in
`engine/net/lockstep/Desync.cpp`. Like that function this accepts an
already decoded replay and verifies the build. The CLI still validates
file data and requests the ordinary compact format, as in
`apps/headless/main.cpp`. The match checksum, CLI flags and report
version are unchanged.

## Comparison data

Compiled an isolated C++20 probe against the original Hash.h. The probe
fed the same u32 prefix, signed i32, u64, simulation number, ten-byte
string, three raw bytes and i64 as the test's _words. Its section hashes
in decimal were as follows.

| Section | Fixed | Float |
| --- | ---: | ---: |
| (start) | 11047178588169845073 | 11047178588169845073 |
| units, detail 1 | 17615780773178200500 | 6181426388890724798 |
| units, detail 2 | 7742564325064110300 | 10276516039072558146 |
| unit 7, detail 2 | 12019300214922324243 | 12019300214922324243 |
| empty | 14695981039346656037 | 14695981039346656037 |

The string and raw byte values had bits 2966824337534132499 and
15475486627826480595. The first had label 2 at coarse detail and
0 after the accepted fine mark. Repeating Transform selected label 2.

## Verification

The pinned interpreter passed 3/3 tests in each numeric mode in
`tests/fledge/modules/hash_sections_test.fdg`. These include a live
match replay captured with state and values, reread and compared with a
compact report and with a different tick. The pre-existing headless
desync filter passed 4/4 in each mode including the original fixed
whole-file checksums. The map host desync filter passed 1/1 fixed.

No complete binary rebuild or full module suite in this stage. Next
check a whole value-bearing replay against the native time-travel
debugger. Native Hash.h still serves other C++ users.
