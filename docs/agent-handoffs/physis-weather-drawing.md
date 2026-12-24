# physis-weather-drawing: handoff, 2026-12-23

Owner: PRISMA with PHYSIS. Branch `claude/project-thread-adi59n`, from `origin/5.2.0` at 521ce39ab. Implementation: 506dff3da.

## What and why

Owner's request: the weather belongs into the engine. The numbers came with `physis-weather`; this stage draws them.
See `docs/physis.md`, "Drawing the weather".

- `engine/render/WeatherVolumes.{h,cpp}`, `WeatherVolumeShaders.h`: one full-screen march (hurricane, up to four funnels,
  the veil) and one pipeline of camera-facing lines (drops, flakes, strokes), after `post.fog`, on the HDR scene.
- `engine/world/PhysisWeatherPresentation.h`: PHYSIS world to `WeatherView`. Speeds are summed up over frame time.
- `PhysisNatureRuntime`: flag `presentation.weather`, default off; the particle funnel gives way only while the frame is HDR.

## Lessons

- The ray comes from the camera's axes and the distance from the depth, not from an inverted matrix: with the near plane
  at 0.1 m the inverse shook by a pixel row over 40 km and cut the hurricane into ledges.
- A drop is placed by `fallen` and `carried`, never by speed times time: else every change of wind moves all of them.

## Checked

Linux GCC: seven tests, among them the frames on GLES3 (llvmpipe) and Vulkan (lavapipe). Pictures in
`docs/evidence/physis-weather-drawing/`.

## Not run

Metal (the text is generated from the same body, never compiled), Mac, Windows, web, phones, speed on a real GPU, the
game client with a map that has the flag, Studio, MCP.

## Open, in this order

1. Metal and the time of the pass on a real GPU; half resolution for the march if it costs too much.
2. Curtains of rain in the distance: now the weather of the camera's cell stands for the whole view.
3. Light of a stroke on the ground, shadow of the cloud; joining the funnel with the clouds of the physical sky.
4. Sound cues of thunder and rain, damage of strokes, a control in Studio, a devlog entry.
