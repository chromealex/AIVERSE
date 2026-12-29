# Handoff: baked light as a whole

2026-12-29, landed in `claude/project-thread-85kgdi`: 148e0abe63, 895efa9cf4, 0c7a382697. Written after the stage, from its commits, `docs/fledge/core.md`.

## Done

- `bake_files.fdg`, `bake_ground.fdg`: folders of baked light, settings, the ground. Connected.
- `bake.fdg`, `bake_gpu.fdg`: the baker on the CPU and the GPU. `bake_scene.fdg`, `bake_store.fdg`, `light_places.fdg`, `mesh_field_gpu.fdg`: the scene, the files, places in the pictures. Not connected: they wait for their callers (Ready list in `docs/fledge/core.md`).
- `best_first.fdg` and `stored_bytes.fdg`: the last two headers of `engine/core` that calculate.

## Results

- PNG files come from std `image`: their pixels are the same, their bytes are not.
- The tests of the modules hold sums; `python3 tools/fledge/module_tests.py` runs them.
- The last full run of all tests (37ee8644ff) is older than these commits.

## Not run, open

- The unconnected modules on a real graphics card.
- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- Callers in Studio and `nemibuild` call the modules, then the C++ of `engine/bake` goes.
