# fledge-gfx — stage 8: what the users of a device share

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/fledge/gpu_budget.fdg` counts the memory that waits for the GPU, the work in the background and the work for a picture;
`gpu_times.fdg` hands the GPU times of a frame and of its parts to the clients that asked. `GpuShares.cpp` has the four classes for callers
in C++, whose headers only declare them now. `stats()` and `used()` return values, not references. A target that compiles one of the headers
links `nemi_fledge`; `nemi_engine` brings it along.

Compared with the C++ before it: 1500 random runs give the same, with the address and undefined behaviour checkers 100 of them.
`tests/fledge/gpu_shares.cpp` has hashes that the C++ gives too.

Run on Linux x64, GCC 13, Release, with the software driver: `fledge_gpu_shares`, `gpu_timing_router`, `compute_profile`,
`spatium_device_background_budget`, `spatium_presentation_work_budget`, the four of `pulse_`, `strata_vulkan_kernel`,
`spectrafx_functional_volume`, `fledge_gfx_vulkan`, `gl_state_cache_gpu`, `rt_scene_contract` and 17 others that include the headers pass.
Not run: macOS, Windows, Android, the whole suite.

Slower than the C++: a call costs 11 to 24 ns more, see the table in `docs/fledge/gfx.md`. Fledge 89 halves it, callers in Fledge end it.

Next: the archives of pages, streaming, render targets and the feedback of pages, GLES/WebGL and WebGPU wait for the next version of
Fledge in `generated/VERSION`.
