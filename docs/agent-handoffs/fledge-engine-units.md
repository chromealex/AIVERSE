# The Fledge code of the engine in a unit for each area

- `tools/fledge/units.py` cuts the C that Fledge writes: `nemi_fdg_start.h` (runtime and std), `nemi_fdg.c` (their state, start of globals),
  `nemi_fdg_<area>.c` for each file in `engine/fledge/exports`, `nemi_fdg_base.c` for `nemi_fdg.fdg`. `tools/fledge/generate.py` calls it.
- Names no longer depend on what other areas hold: a change in one area leaves the files of the others as they were, but for single lines.
  Exports and the C++ sides kept their names. After every merge the files are made again, also without a conflict.
- clang -O3 under load: the old file 397 s in one piece; now 17 to 171 s for each unit, at the same time. By hand: `tools/fledge/object.sh`.
- Speed, old file against units, clang -O3: cloth 0.43 and 0.43 ms, soft ground 0.69 and 0.69 ms, its body 9.04 and 9.00 ms.
- 322 tests on Linux with gcc after the cut. Three failed only because the raised package `zstd` packs into other bytes: recorded anew
  (`zstd`, `pack_file`, `splat_files`; what comes back is the same). `mods_mcp` needs a program that this build does not have.
  `spatium_gpu`, `nav_gpu` and `bake_gpu` passed on Vulkan (lavapipe).
- In the same push: waves of the open sea and archives of the horizon. The sea against the C++: 36 seas, sums at 40 places, differences up to
  a thousandth from sums in 32 bits. 256 points: 12.1 ms in steps of at most 0.99 (10.4 and 0.94 before), a place 25 us (17.5 with AVX2 and 36
  without before; gcc 78, it makes no vectors of the C). The archive: 6,000 random and damaged files, the same bytes and answers; 27 refusals have another text.
- Not run: the units with MSVC, MinGW, WebAssembly, Apple, Android and 32 bits; scripts of web probes and showcases that name the files; real GPUs; Studio.
