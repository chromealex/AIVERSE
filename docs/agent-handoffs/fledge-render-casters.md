# fledge-render — what throws shadows for the rays of LUMA

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-lighting-host.md.

- `cast_draw.fdg`: `LumaRigidModelCasterSource.h`, `LumaModelDrawCasterSource.h`, `ModelCpuPosePrimitive.h` (`bend`; the vertices are in `moved_vertices.fdg`).
- `cast_holes.fdg`: `ModelCheckedAlphaDrawSidecars.h`, `ModelCheckedNearestCutout.h`, `ModelCheckedPackedWindRig.h`.
- `cast_roster.fdg`: `LumaMixedCasterRoster.h`, `LumaCasterDrawRoute.h`, `LumaRtDeformCasterSource.h`. A renderer gives a `Painter`, the passes of rays a `Bender`.
- `cast_owners.fdg`: `LumaMixedSceneOwners.h`.
- No C functions were made. `ground` of `cast_rows.fdg`, `WIDTH` of `wind_rig.fdg` and `clash` of `gi_movers.fdg` are public now.

Compared with the old headers by a scratch program, GCC and Clang: 3000 random games, no difference (numbers in docs/fledge/render.md).
`fledge test cast_owners.fdg`: passed, with the tests of the files it uses.
Only read, not compared: bodies that the card bends (`Bender`, `hear_posed`), `cast_owners.fdg` beyond its own test.

Next: `LumaStrataCasterSource.h` on the new STRATA files, the small headers of LUMA that are left, then `GeometryScene`.

RUN: cloud Linux x64, the comparison and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
