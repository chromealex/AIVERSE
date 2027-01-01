# Offline Skirmish examples

Implementation 29c866a4f1.

Base 0bfcd91803. Progress before integration 31.4% switched and 58.6% written.

The verifier used to require a folder named native even for the two explicit
Skirmish factories. Accept exactly examples/native/libraries and
examples/native/strategy as well. Keep the existing manifest and require
a native installer with no AI override there. Generic distributions stay
separate. Use headless_kit.py create with --native-dir pointing at the
chosen example and pass NEMI_FLEDGE_HEADLESS_KIT and NEMI_NATIVE_DIR
explicitly to the consumer.

Built each example for arm64 Release fixed and float with NEMI_HEADLESS_ONLY,
FLEDGE and NEMI_FLEDGE_SOURCE unset during consumption. No C++ compiler
in any of the four CMake caches. Eight CTests passed (manifest and real
game per build). Three Python tests passed for bound installers, local
reuse and the two new paths including stale and unsupported inputs.
Both CLI test drivers also passed --native in both modes. Checked 300 ticks,
including custom settings and three restores for library_demo.

Corrected the previous baseline in fledge-apps-library-demo.md. The engine
was Release but the extra example translation units had lacked -O3. Linked
the original consumers again with -O3 -DNDEBUG and contraction off against
257968fad3 in both modes. Same Skirmish seed 3, 0 workers, one warmup and
11 measured runs, alternating launch order. Median simulation milliseconds
for 240 seconds of play and the matching final checksum follow.

| Example | Mode | C++ | Fledge kit | Checksum |
| --- | --- | ---: | ---: | --- |
| library | fixed | 614 | 221 | d8e8e7d580c15a35 |
| library | float | 607 | 217 | ff24adcfae948320 |
| strategy | fixed | 622 | 225 | 535ffee823d2f279 |
| strategy | float | 618 | 218 | ea5a563c6180a400 |

The C++ linker reported reduced common section alignment. No link failed.
Next integrate the independent community host. Refresh kits on any engine
input change, including the additional library modules of this batch.
