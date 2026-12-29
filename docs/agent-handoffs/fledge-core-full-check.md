# Handoff: the whole branch built and tested

2026-12-29, branch `claude/project-thread-85kgdi`.

## Linux x64, commit 37ee8644ff

- Everything is built, tests too. 1514 of 1543 tests passed, 4 were skipped.
- 27 of the failed ones ran a second time. `subsurface` (265 s, a timeout before), `rt_gbuffer_vulkan` and `rt_deform_visibility_vulkan_compile` passed. Ten tests of rays
  on Vulkan were skipped: the driver there cannot trace rays.
- They failed again: `nemi_net_tests`, `skill_routing`, `skill_audit`, `skill_library_isolation`, `engine_layers`, `numeric_mode_debt`, `fledge_voice_net`, `polaris_pairs` (abort),
  `fledge_match_config`, `fledge_match_people`, `fledge_forest_draw`, `fledge_ground_tasks`, `fledge_model_shapes`, `library_anatomy_damage`.
- Not repeated or not built: `fledge_metal_texts`, `subsurface_frame_vulkan`, `fledge_planet_pieces`, `fledge_crowd_sites`, `compute_gpu_vulkan`, `compute_gpu_gles`.

## macOS arm64, commit d5311a3956

- 1471 tests: 1331 passed, 127 failed, 1 timeout, 5 not run, 7 skipped.
- 115 of the 127 only compare a recorded sum. Clang takes the arguments of a call in another order than GCC, so tests that draw two random numbers in one call get other
  input. `tests/fledge/by_order.h` and one number per statement solve it: 44 tests are ready that way, not landed yet. 35 more differ between ARM and x86-64.
- The other 12: `fledge_metal_texts` (`sin` is ambiguous in `engine_graph_crown_far`), `geometry_clipmap_gpu_contract`, `terraweave_grass_meadow`, `bunker_wars_mind`,
  `numeric_mode_debt`, `skill_audit`, `skill_routing`, `skill_library_isolation`, `library_anatomy_damage` (speed), and `world_shard_processes`, `online_backend`,
  `authority_server_handoff` (network).

## Not run

- Whole builds with MSVC, MinGW, for the web, iOS and Android; real graphics cards; the Studio and the game clients by hand; the quick check of the Mac.
- A full run at a commit newer than 37ee8644ff.

## Next

- Give the failures to the threads of their areas and repeat the run on a newer commit.
- The Mac is taken by release 5.2.1 until its jobs end; no new full build there before that.
