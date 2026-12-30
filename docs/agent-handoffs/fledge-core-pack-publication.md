# Open pack file publication

Implementation 10fc0f0717.

Compared PackWriter::write, writeSplitFiles and writeFileAtomic against
pack_writer.write and write_split_files. As in C++, finish the in-memory
build before writing anything, publish the base first and replace each
file by a same-directory rename. A later chunk failure can leave the new
base in place. There is no transaction across the set of output files.

A single publisher must own the output folder. The Fledge implementation
refuses occupied .tmp names including hard links, rejects unsafe chunk
names with the reader's shared check, and relies on fs.rename replacement.
It never removes an existing destination to retry a failed rename. These
are deliberate differences from the old host. This is for open packs only.

Use the compile command in fledge-core-pack-writer.md and pass a fresh
nonexistent output subdirectory to the resulting fixture. The native
fixture returned 0 for one and three workers and read back the ordinary,
base and part bytes. A one-byte budget and a regular file in place of
the chunk directory exercised the failure paths. On macOS arm64 with
7e23e18aa9 the four focused pack writer tests passed per numeric mode.
They cover the same outputs and failures, stale staging links, traversal
rejection and reopening a split file through actor_content.reader on disk.

Progress before landing was 31.3% switched and 58.4% written. Next connect
a packaging caller. No protected packaging, network throughput or Windows
validation here. Keep PackWriter.cpp until its native callers migrate.

The combined module_tests.py run of pack_writer, actor_content and
chunk_store passed. Fledge source line endings and the engine feature
manifest passed their checks.
