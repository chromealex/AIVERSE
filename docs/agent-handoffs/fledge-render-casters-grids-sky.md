# fledge-render — shadow casters, probe grids, dark corners, needs of MACRO, sky and mirrors

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-gi.md.

- `cast_rows.fdg`, `probe_grids.fdg`, `ao_covers.fdg`, `mixed_plan.fdg`: numbers of LUMA that need no graphics device.
- `screen_needs.fdg`, `grain_count.fdg`: what MACRO has to draw.
- `radiance.fdg`, `exr.fdg`, `sky_bands.fdg`, `flat_mirror.fdg`: files with measured light, the light of the sky, flat mirrors.
- C++ that is left hands the numbers over: `engine/render/fledge/{ProbeGrids,AoCovers,MixedPlan,GrainCount,SkyLight,ExrFiles}.cpp`,
  `engine/render/{LumaCastRows,LumaReliefPacket,MacroScreenNeeds,PlanarMirror}.cpp`. `uploadRadianceHdr` stays C++ (a call of the graphics device).
- Next: ground treads, procedural models, behaviour of cameras; then `GeometryScene`, and the parts of LUMA and GI that call the graphics device.

Compared with the C++ before on GCC and Clang; digests and speeds: docs/fledge/render.md.

Results on Linux, GCC, before the merge with 9d65d9b958: 29 tests of ctest passed, 0 failed (the five new tests of `tests/fledge`, casters, HDR, EXR,
mirrors, probe grids, dark corners, MACRO needs, splats, clipmap). `nemi_tests` was not finished then: 0 checks run on this stage alone.
After the merge with 9d65d9b958 (Fledge 90dc4d3cc0): 13 tests of ctest passed, 0 failed (the five new ones, HDR, EXR, mirrors, camera files, splats, view
estimate, dark corner levels, cell range). `nemi_tests` has not been built on the merged tree yet: 0 checks run.
Not run: Studio, client, MSVC, macOS, iOS, Android, WebAssembly.

