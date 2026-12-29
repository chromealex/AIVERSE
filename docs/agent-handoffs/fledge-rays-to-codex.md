# fledge-rays — handing over: movement, rays, probes, mirrors and shadows of `Renderer3D`

Target 6.0.0, shared branch `claude/project-thread-85kgdi`. All work of this part is there; nothing is half done on another branch.

## Done

Stage 1, [fledge-rays-trails.md](fledge-rays-trails.md): `trail_pass.fdg` (Renderer3DMotion.*), `cover_pass.fdg` (Renderer3DReactive.cpp). Equal to the C++
on 10000 random scenes. Not connected, because the renderer of scenes is still C++; the old files stay until then.

## Left, in this order

Nothing of these has been begun. Line counts are of the C++ in `engine/render`.

1. `Renderer3DRayTracing.cpp` (841), `Renderer3DTrace.cpp` (202), `RtHitShading.h` (280).
2. `Renderer3DProbes.cpp` (343), `ReflectionProbes.h` (108), `Renderer3DMirror.cpp` (278), `Renderer3DReflect.cc` (158).
3. `Renderer3DVirtualShadows.*` (1334), `Renderer3DShadows.cpp` (443).
4. `Renderer3D::resolvePrisma` at the end of `Renderer3DMotion.cpp` (the order of the end of a frame; it needs 3), then list that file under "Ready" in
   `docs/fledge/rays.md`. The read-back of the covers for MARKUP in `Renderer3DReactive.cpp` comes with the owner of the frame.

Look first at what is in Fledge already; by their names these are near, but I have not compared them with the files above: for 1 `ray_scene`, `ray_tables`,
`ray_plans`, `ray_pose`, `gpu_rays`, `gpu_trace`; for 2 `probe_rooms`, `probe_grids`, `mirror_rooms`, `flat_mirror`, `ray_mirror`, `ray_smooth`; for 3
`shadow_asks`, `shadow_owner`, `shadow_atlas`, `shadow_pages`, `cast_*`, `sun_*`, `lamp_*`. Models, draws, programs and textures of a scene:
`drawn_model`, `model_queue`, `model_batches`, `model_programs`, `texture_slots` ([passes.md](../fledge/passes.md)).

## How to compare with the old code

`tests/fledge/compare/trail/` is the whole comparison of stage 1 and a pattern for the next ones; its head says how to run it. It builds in about 20 seconds
without the engine: the old `.cpp` files are compiled from the tree and what they never reach stays unlinked.

- A module `NAME_trial.fdg` makes random scenes from a number, tells them as a flat row of numbers (`cells`), and runs the new code on them.
- `t.cc` (not `.cpp`: `land.sh` checks the syntax of those alone, without the header that the build makes) reads that row, fills the old classes, and runs the old code. Both sides draw on `tests/fledge/trace_device.h`; its sum, the number of calls and
  all numbers told have to be equal, with GCC and with Clang.
- `NEMI_TRACE=1` writes every call of both sides; the first line that differs shows the fault.
- Then a test in `tests/fledge/modules/NAME_test.fdg` with a recorded sum on `pretended_gpu.fdg`: `python3 tools/fledge/module_tests.py NAME`.

## Rules of the owner that are not written elsewhere in this part

- Every ability moves, also one that only tests use. Packages and std of Fledge first; no copies of their algorithms.
- Fledge calls Fledge: no C++ bridges that would go before 6.0.0.
- Slower places are noted with numbers in `docs/fledge/<area>.md`; speed comes at the end, before 6.0.0.
- Every stage gets a handoff, pushed with it. Reports name both percentages of `python3 tools/fledge/progress.py` (it needs `origin/6.0.0` fetched).
- Land with `FLEDGE=... tools/fledge/land.sh`. `engine/fledge/generated/VERSION` names the compiler.

## Traps

- No tuples, no `resize`; keys of maps are only whole numbers, `str` and enums; `sort` works in place; `xs[a..b]` is a copy; numbers in an array literal are
  `f64` unless wrapped in `f32(...)`.
- Two modules used together must not define a public function of the same name.
- In C++, never two random calls in one argument list: GCC and Clang take them in another order.

Not run in this part: the whole engine, MSVC, macOS, the web, real cards, speed.
