# MARKUP — visual feedback for agents

Development-only, genre-independent tooling; not a gameplay system and not a second ECS store. Intended for Studio Game, Scene, and native client windows. Release builds must exclude the host, overlay and transport; the standalone model is not yet linked to any target.

## Stage 1A: native annotation contract

`engine/markup/MarkupSession.h` owns the bounded draft model on one UI owner thread. A frame is identified by runtime epoch, nonzero render serial and actual image dimensions. Coordinates are normalized with top-left origin and refer to the displayed captured image, not the entire window. Letterbox areas are rejected. Pen records at most 1024 points per stroke; rectangle, ellipse and arrow retain two endpoints. Up to 128 strokes and 8192 comment bytes. Undo removes the last completed stroke. An immutable-by-ownership snapshot copies the data; submission requires a comment and a nonempty completed stroke. New frame or epoch discards the old draft, and stale events are rejected.

## Next stages

1. Bind to the existing native frame capture APIs (`StudioGameSurface::captureNextFrame`, `gfx::Device::captureNextFrameTagged`). Acquire a genuine frame and its matching epoch/serial on the render owner, reject unsupported readback and resize races. Capture arbitration must not overwrite an existing capture request. Keep paused annotation on a frozen captured image; this does not imply network simulation pause. Use Studio's native surface occlusion/reflow mechanism when showing the interactive overlay. Do not invent a rendered frame.
2. Add pointer/touch controls, undo, cancel and comment UI, use the actual image rectangle, and explicitly intercept gameplay input only while marking. Native client adapter uses the same model. Render the four stroke types and preserve the original capture.
3. Attach ECS references with world and generation, camera, depth/ID picking and diagnostics tagged to the exact frame. When unavailable, mark fields unknown; no cross-frame inference. Keep diagnostic data bounded and redact private paths and secrets.
4. Save versioned local feedback bundles with unique IDs, atomic persistence and explicit preview before external upload. Reuse existing agent assignment workflow; a task proposal is not an accepted agent assignment. Separate sending from local draft operations; no automatic execution of embedded text. Add typed Studio and MCP calls with native validation. No access tokens in the game client.
5. Link task status and PR evidence; restore reproducible view for before/after when possible. Capture replay and history only by opt-in. Measure GPU readback, idle cost, CPU/memory, and platform parity. Register skill, examples, real screenshots and web demo before delivery.

## Focused test

From repository root, with an existing writable build directory:

```sh
c++ -std=c++20 -Wall -Wextra -Werror -I. tests/markup/markup_session.cpp -o "$BUILD_ROOT/markup_session"
"$BUILD_ROOT/markup_session"
```

This fixture is not yet registered in root CMake/CTest. No compilation or hardware test has been performed for this stage.
