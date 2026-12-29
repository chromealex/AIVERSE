# fledge-gfx — the choice of a GPU and the reports of the twin bench

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/fledge/gpu_choice.fdg` chooses between several GPUs and knows the names of weak and mobile ones; the settings of a game and the
Vulkan device (by a link in `engine/gfx/fledge`) use the same rules, which stood there a second time. `engine/fledge/twin_report.fdg` has the
median and p95 of times, the JSON and the table of the twin bench, and whether a run passed. `GpuChoice.cpp` and `TwinBench.cpp` carry
them to callers in C++. What stays in C++: running the cases, which are C++ still.

Compared with the C++ before: 20000 random names and lists of GPUs, 400 random reports: the same answers and tables; numbers in the JSON
are the same to six digits, without exponents. `fledge_gpu_choice` keeps the hashes. Linux x64, GCC 13.
Not run: macOS, Windows, a computer with two GPUs.

Next: the profile, policy and report of `engine/compute` as one object with state.
