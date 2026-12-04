# Linux CI verification, 2026-12-04

Source 31d9b2211390d24f1c40d7484d429cd20853a41c, GitHub Actions run 47280799139.
CMakeLists.txt applies EGL_PLATFORM=surfaceless to terraweave_gles3_forest on
hosted CI. tests/render/rt_deform_visibility_vulkan.cpp and
tests/vivid/vulkan_vertex_override.cpp both use aiverseMain.

Inspected the actual CTest logs. Linux x64 Clang job 144865769095 and ARM64 GCC
job 144865769135 passed terraweave_gles3_forest in 9.16 s and 8.37 s respectively.
Both passed vivid_vulkan_sculpt_id, rt_deform_visibility_vulkan_compile and
vivid_vulkan_vertex_override_compile. No hardware ray tracing claim.
The jobs failed on macro_appearance_shaders and macro_analytic. The x64 GCC
runner received a shutdown signal. Windows also reported aiverse_battle_tests
and Android reported app death on emulator. This verification is for the listed
tests only. No platform implementation changes.
