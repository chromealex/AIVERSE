# Headless with a separate native module directory

Base e3cb7407f8, selector 85aead7411. Rebuilt on arm64 through b1092ad510.
The native engine/game/native/Directory.cmake can take NEMI_NATIVE_DIR
independently of NEMI_CONTENT_DIR. Build.cmake registers that module
while both luaTwinParity and headless_twins search for Lua twins inside
the project. The project therefore has to be checked separately.

AUTO now recognizes the exact Income, Strategy, Libraries and flat World
Processes factories outside the game directory. Check both pins and the
module requested by the composed rules, even for the engine's own example
directories. Check again at build time. Keep the generic installer for
Strategy and Libraries. Refuse a second local native directory, a linked
input, different registration or a modified implementation. This does
not switch the planetary factory, typed Income, protected projects or
arbitrary C++ sources to the generic binding.

## Checks

The new tests/tools/fledge_headless_installer_copies.py cases failed
first at Income selecting OFF. The first implementation let a nested
BW factory inherit the outer optional CMake argument. Added an argument
count check. The complete fixture and fledge_headless_copies then passed,
including same-timestamp changes, a directory created after selection,
both numeric modes and generic binding keys. The CMake fixture checks
selection without compiling every variation separately.

Compared the generic Release runner with the native Release executables
registering the corresponding source. Staged data without native/ from
the existing Income, Strategy, Libraries and flat world_processes checks.
Used fledge_headless_examples.check for exact save and bot bytes, crossed
loads and restore at tick rate 20. Used headless_speed.measure and compare
for eight alternating pairs after warmup, zero workers, seed 3 for the
first three and 7 for world_processes. Discarded an earlier Strategy
attempt with a debug executable. Other builds ran during some timings.

| Module | Mode | Ticks | Native ms | Fledge ms | Checksum |
| --- | --- | ---: | ---: | ---: | --- |
| Income | fixed | 2400 | 4 | 2 | 9de8202cd53d0e4a |
| Strategy | fixed | 4800 | 630 | 223 | 535ffee823d2f279 |
| Libraries | fixed | 4800 | 741 | 255 | d8e8e7d580c15a35 |
| World Processes | fixed | 1200 | 103 | 40 | 6e4f3b434c968df5 |
| Libraries | float | 4800 | 624.5 | 217 | ff24adcfae948320 |
| World Processes | float | 1200 | 102 | 39 | 703ffdad862165b0 |

No detached float Release timing for Income or Strategy. The integrated
standard core USER and BAD fixtures matched the native CLI log lines
and checksums in fixed and float. Both runners passed actor archives,
voxel exchange and standard override checks. Continue with the remaining
ScriptStd groups and native hosts before removing the fallback.

Integrated fixed Release passed all 32 selected CTests and matched 108
original checksum rows. The raid test with 24 alternating pairs per case
passed nine speed comparisons per numeric mode. Grid loop medians were
8 versus 8 ms fixed and 8 versus 8.5 ms float (Fledge versus native).
Progress through b1092ad510 was 31.4% switched and 59.8% written.
