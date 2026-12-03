# MACRO Stage 06B — screen-driven meshless sampling

Branch: `feature/macro-microgeometry-20261130`.
Source: `7288099f07c1cc1003b716f75dbeff4f74022b49`.
Test source: `c689bafe3b3323c618ce02108999ac9d51e5c642`.
CMake: `3072dc7fe7f38dbf7328da03a94d6209d00f0644`.
Documentation: `a7b6b82dc658da72c012363cb6eafe898cebf51d`.

Owner requires many virtual points directly on selected LOD0/STRATA surfaces,
density driven by actual render resolution, no separate mesh and extreme zoom.
MacroScreen.h/.cpp supplies constant-size per-view grid, 64-bit sample count
and random-access sample coordinates, perspective-correct triangle reference
interpolation with shared-edge ownership, normal/height point evaluation.
Macro1 default is one per 2x2 pixels; Macro2 one per pixel; Macro3 2x2 per
pixel. Configurable supersampling and global budget lower density over the
whole viewport. 4K/8K logical sites are counts, not GPU benchmarks.
The grain-local double-precision hierarchy is complementary, not a second
point allocation. No derived Model path remains in the current branch.

Tests: NOT RUN. macro_screen source registered in CMake. No full checkout
or real Metal/Vulkan validation in this environment.
Limitations: CPU triangle oracle needs clipped frontmost source data;
renderer visibility capture, displaced depth, material sampling on device,
GPU execution/coverage and actual visual output pending. Existing base
renderer remains unchanged. Next: bounded GPU point evaluation from
renderer-owned visible samples, then actual visibility/point resolve.
