# Select the verified script lab and benchmark in float AUTO
Apps, claude/project-thread-85kgdi.
Implementation 7b89fa35a2.


The new selection test failed with float OFF on lua_lab before the
change. The numeric gate already admits only deterministic and float.
Apply the existing built-in script hashes and map sequence checks to
both modes. tests/tools/fledge_headless_auto_lab.py passed both modes
for both projects, changed dependencies, altered maps and checkout EOLs.
Keep protected builds, unknown Lua scripts and external bindings under
their existing policies.

After the snapshot JSON fix, tests/tools/fledge_headless_float_lab.py
passed on the original ARM64 C++ Release 257968fad3 and the standalone
Fledge build. Seed 7, 300 ticks, lab plus eight handler maps, same saves
and bot sidecars, log, replay body, own playback, foreign build rejection
and both cross-loads. Three verified restore paths per runner. Thirteen
more maps had identical 40-tick logs and successful replay for seed 1,
including all n5000 cases.

tools/fledge/headless_speed.py in float, seed 1, one worker, 300 ticks,
eight alternating pairs after warmup. Medians in native / Fledge order.
The smallest improvement was n100_order, only 1 ms. Treat that one as
near parity. All nine passed mean step and ordinary loop timing.

| Map | Loop ms | Step us | p95 us |
| --- | ---: | ---: | ---: |
| lua_lab | 53 / 22 | 146.30 / 64.00 | 301.5 / 191 |
| n100_idle | 13 / 11.5 | 20.95 / 17.45 | 26 / 22 |
| n100_read | 31 / 12 | 80.17 / 19.24 | 100 / 24.5 |
| n100_unit | 38 / 26 | 105.06 / 63.89 | 123 / 73 |
| n100_state | 41 / 15 | 110.68 / 28.47 | 141 / 33 |
| n100_order | 50 / 49 | 144.02 / 140.81 | 198.5 / 178.5 |
| n100_field | 270 / 33.5 | 875.93 / 81.83 | 933 / 93.5 |
| n100_data | 41 / 14 | 112.78 / 22.79 | 141 / 28 |
| n1000_near | 133 / 90 | 403.97 / 267.74 | 477 / 303.5 |

Progress 31.3% switched, 57.8% written. Timing covers this machine
and these inputs. Check subsequent changes against the native binary.
