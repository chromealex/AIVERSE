# fledge-gfx — the choice of a GPU and the reports of engine/compute

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/fledge/gpu_choice.fdg` chooses between several GPUs and knows the names of weak and mobile ones; the settings of a game and the
Vulkan device (by a link in `engine/gfx/fledge`) use the same rules, which stood there a second time. `engine/fledge/twin_report.fdg` has the
median and p95 of times, the JSON and the table of the twin bench, and whether a run passed. `GpuChoice.cpp` and `TwinBench.cpp` carry
them to callers in C++. What stays in C++: running the cases, which are C++ still.

`engine/fledge/compute_report.fdg` writes the report of the compute profiler for Studio and MCP and checks the actions of its panel;
`computeReportText` gives it as text, `computeReportJson` as `Json` for callers in C++.

Compared with the C++ before: 20000 random names and lists of GPUs, 400 random reports: the same answers and tables; numbers in the JSON
are the same to six digits, without exponents. `fledge_gpu_choice` keeps the hashes. The report of the profiler
is the same in 46 states of 12 random runs. `fledge_gfx_vulkan` passes with the software driver. Linux x64, GCC 13.
Not run: macOS, Windows, a computer with two GPUs, Studio.

Next: counters of the profiler and the state of the policy, which stay in C++ while callers in C++ count from many threads.

## Speed, 2026-12-29

- Whether a name is of a weak phone: the family is looked for first. 74 ns, the C++ takes 120 (354 before the change, same machine and run).
- The report of the compute profiler writes one list of pieces: 1.05 ms, 1.16 before the change, the C++ takes 0.77. The rest is reading the text
  again into `Json` for callers in C++.
- Same hashes in `tests/fledge/gpu_choice.cpp`, the report is the same in 46 states. Generated files are not refreshed here.
