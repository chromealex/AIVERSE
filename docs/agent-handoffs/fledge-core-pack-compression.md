# PackWriter uses the Fledge compression queue

Implementation 1a3880072c, generated library 8339865b86. Base 5d8cc505a4.
Checked the Fledge zstd package and engine/fledge/pack_file.fdg. The native
writer and the standalone Fledge writer share file checksums, level selection,
job assignment, compression and the one-in-32 saving rule. PackWriter borrows
memory inputs until the call returns and owns disk bytes and output strings.
Inputs beyond the Fledge string limit still use the host checksum path and
remain stored. No key handling or protected format changes.

Initial fixed batches stalled on the slowest member. A queue using one
consumer per file then ran serially from 64 jobs because the Fledge runtime
times the first eight iterations before launching workers. Limit automatic
consumers to 32 and explicit ones to at most 63. This bounds workers only.
An atomic cursor assigns the next owner and results are returned in pack
order. Interleaving two byte streams on one worker removed the measured
single-thread regression. The tests cover 128 items and widths up to 256.

## Native comparison

Build tests/fledge/compare/pack_compression.cpp twice, once against
PackWriter.cpp at 5d8cc505a4 and once against the switched writer. Both
use clang++ -O3 -DNDEBUG -ffp-contract=off -fno-fast-math on macOS arm64.
Use a matching Fledge runtime, core, base and pack translation unit for both
variants. The first attempt with an old archive lacked tn_del_arr_fill.
Mixing the new runtime and old base then crashed the control program.
Rebuilding the base resolved that. The control matched the original sample.

Arguments are threads, file count and timed builds. Compare stdout byte for
byte. Stderr reports mean microseconds per build after a warmup. Below are
medians over 14 alternating pairs of five builds each. The 32-file stream
was 310548 bytes and the 128-file stream was 1181181 bytes. Every comparison
matched including all split parts. The separate pack_writer.cpp golden
fixture also passed its disk and failure checks.

| Files | Threads | Prior us | Fledge us |
|---|---|---:|---:|
| 32 | 1 | 8472 | 8250 |
| 32 | 3 | 4266 | 3885 |
| 32 | auto | 3017 | 2571 |
| 128 | 1 | 31335 | 31133 |
| 128 | 3 | 15738 | 14355 |
| 128 | auto | 9360 | 7425 |

These figures cover in-memory builds. They exclude directory walks and
publication. The native path still owns I/O, output assembly and protected
packaging. There is no Ready entry for the whole writer.

## Integrated checks at 55f6d2e926

The Mac x86_64 debug build of assetpipe and nemibuild passed. Running
tests/tools/fledge_pack_compression.py on the old and new assetpipe produced
18 byte-identical sets from 92 entries including empty and duplicate data.
Both tools verified all 18 sets. Output sizes were 187875 bytes compressed,
2953767 stored and 188115 across four split files. An additional macOS
lua_lab generate-only run triggered a native build and is still pending.

The standalone compression tests passed 3/3 fixed and 3/3 float.
tools/fledge/module_tests.py passed headless_playtest_files, headless_actor,
headless_cli, twin_loop_results, twin_iterators, pack_reader, pack_writer,
actor_content and chunk_store. tests/fledge/source_lines.py passed.

tools/fledge/progress.py reports 31.3% switched and 58.4% written.
Legacy lines fell from 674258 to 674252, with 265512 ready and 408740
left to write. Next check full host generation and remaining native I/O.
