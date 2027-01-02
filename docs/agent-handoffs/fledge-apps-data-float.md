# Data projects in both numeric modes
Apps, claude/project-thread-85kgdi.
Implementation ec549a7304.


Allow float as well as deterministic for the five checked repository
examples with no native directory. The CMake fixture reuses one cache
for both modes, a foreign native directory and a same-named foreign
project. All five combinations of projects passed those checks.

tests/tools/fledge_headless_examples.py adds the turn-based game and
keeps separate native digests by numeric mode. For each of seven maps
the macOS x86_64 native and standalone runners exchanged saves at
second two, matched all bytes and reached the original checksum at
second four. This passed in deterministic and float. The float fixture
was then configured with examples/projectiles, rebuilt in AUTO and
passed all six registered headless CTests. ARM float and cross-platform
save exchange were not run. Custom native projects remain separate.
