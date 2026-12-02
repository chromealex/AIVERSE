# Check deformation buffer size before allocation

PR 283, issue 260. The vertex byte count uses a wide intermediate on every architecture.

Implementation paths: engine/render/RtDeform.cpp.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/283 at 43cb6f5e7. The author verified Linux clang and GCC, MinGW and Android; the Linux rt_dynamic_geometry_vulkan workload passed.

The Mac Debug rt_scene_contract CTest passed.
