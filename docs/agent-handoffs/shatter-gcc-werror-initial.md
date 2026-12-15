# shatter-gcc-werror — initial handoff

Branch `fix/shatter-gcc-werror`, base `main` at 55040a191a. Code commit: 1ec9449cfa.

## Problem

Linux CI with gcc and `-Werror` stops on main:

```
examples/destruction/building_demo.cpp:342:18: error: unused variable 'top' [-Werror=unused-variable]
tests/render/compute_gpu_destruction_fixture.h:288:21: error: loop variable '<structured bindings>' creates a copy from type 'const std::pair<unsigned int, unsigned int>' [-Werror=range-loop-construct]
```

The first stops `aiverse_shatter_building_demo`, the second `aiverse_compute_gpu_vulkan` and `aiverse_compute_gpu_gles`.

## Change

- `buildFrameBuilding()` no longer declares `top` (nothing reads it there; `floorBase` has no side effects).
- The seed loop in the destruction GPU fixture binds `const auto& [n, seed]`.

## Test

The build itself, then the `compute_gpu_vulkan` and `compute_gpu_gles` ctests on lavapipe / Mesa.

Linux CI (gcc and clang, GPU tests): pending.

## Not run

- Windows, macOS, iOS, Android, web; the Mac quick gate.

## Next step

Linux CI result; review; squash into main.
