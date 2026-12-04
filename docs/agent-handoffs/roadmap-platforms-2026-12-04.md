# Platform recheck, 2026-12-04

Revision 2e4f319a577f83c52b7a3cc6004a268c50fec079, codex/road-platform-evidence-dec04. Only roadmap and records
changed. The runtime tree is identical to 386f44a1d and CI revision 282782cb0.

docs/devlog/systems.json
docs/features/museum-ios-quality.json
docs/features/render-subsurface.json
docs/features/rt-reflections.json
docs/features/terraweave-arbor-shoots.json
docs/features/web-recovery-terrain.json

Release Mac CTest passed walk_controls, render_device_epoch, rt_scene_contract,
terraweave_arbor, studio_pbr_adapter and studio_material_validation.
The Mac target aiverse_subsurface_tests is unavailable without Vulkan and
glslang. Linux x64 GCC job 144939119260 steps 6 and 7 passed on Mesa.
This is not a result for the entire job. Previously recorded hardware
evidence covers iPhone 15 Pro controls and cones, plus M3 Ultra full and
hybrid RT. No new physical phone test. See the individual test references.

Built Release skirmish Web with aiversebuild, ran Chrome with explicit
WEBGL_lose_context in desktop and emulated touch profiles, and observed
60 tier-1 terrain draws at each restore sample with no reported GL errors.
Cold and repeat first frames in ms were 2420.9 and 1050.6 for desktop,
3536.8 and 1256.9 for touch emulation. No Safari or phone claim.
Site check passed with 123 entries. No public API or persisted file changes.
Next record repeat tests, validate each manifest and run Mac quick.
