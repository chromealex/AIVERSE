# Generating every Fledge library with one compiler at a time

Implementation 844e1b800f.

Base 1e73794e8d. Last local measurement 31.3% switched and 58.4% written.
The native float and deterministic headless builds share a generated C
library. Its fixed and float translations used to run in parallel,
each with two target widths, alongside three other libraries.
Small volumes can run out of space before the first merge completes.

Set FLEDGE_GENERATE_SERIAL=1 for tools/fledge/generate.py or
tools/fledge/land.sh to keep the same coverage and order with one
compiler at a time. The default retains concurrent generation. Numeric
variants release their private temporary files after reading the result.
The CPU pool that compares C text stays parallel in both cases.

tests/tools/fledge_generation_order.py compared both schedules with
fixture translations, checked feature lists and checked the lifetime
of each variant. With the pinned release compiler the sequential
--check passed for nemi_shader_tool_fdg and nemi_cpu_fdg. The first
attempt to start this check timed out in approval review before starting
the command. A retry succeeded. Compare the generated tree at landing
against 1e73794e8d, which already contains both regenerated libraries.
