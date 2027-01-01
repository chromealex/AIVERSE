# LENS camera project assets

Implementation 0de5e781d8.

Base `6f864c9747`. Last measurement before integration was 31.3% switched and 57.2% written.

## Source comparison

- `engine/sim/CameraComponents.h` maps to the existing `world_cameras` eye and output pools. `game/camera_scene.fdg` adds ECS pools for names, update policies, lens drive settings and up to eight sampled texture keys. The scheduler adapter emits the fixed eight-key stride used by `CameraRenderScheduler.h` and passes layered views to `camera_order`.
- `engine/sim/CameraSceneAsset.h` maps to `load` and `to_json`. The loader checks version, camera count, IDs, clips, target keys and total texture pixels before mutation. It reads projection, output, viewport, stack, updates, rig, physical lens, follow, shoulder, rail and shake. Preset expansion uses `camera_blocks.framings`, replacing a nested block as a whole. On attachment failure it undoes created entities in reverse order and restores the caller's prior result list. The writer takes local transforms from the hierarchy, keeps five decimal places of precision as in `Json::number(Real)`, and omits runtime data and dependencies.
- `engine/sim/CameraProjectLoader.h` maps to `load_project`. Create a scene with `scene(h)` for the caller's hierarchy. Load at startup and pass `s.c` to `world_cameras` after the hierarchy update. The loader reports an unavailable or non-file path as a missing asset. File read and JSON errors propagate from Fledge.

## Verification

`tests/fledge/modules/camera_scene_test.fdg` passed 5/5 fixed and 5/5 float on the pinned interpreter with filter `camera scene`. The first three tests follow `tests/render/camera_scene_asset.cpp` including a real temporary project file, the Overview camera, presentation eye position, duplicate outputs, exact budget and a stale second hierarchy slot. Other cases include preset expansion, texture order, exposure controls, invalid rail, bounds, seed, clip and count, and a second JSON round trip. Imported camera math modules reported existing f32 literal precision warnings.

CPU authoring scope only. No native renderer, captured frames, GPU validation or generated changes. Next run the native camera scene and lens fixtures before switching host callers.
