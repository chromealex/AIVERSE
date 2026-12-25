# physis-dust-front: handoff, 2026-12-25

Owner: PHYSIS with PRISMA. Branch `claude/project-thread-adi59n`, from `origin/5.2.0` at a1a8d3a7f. Implementation: 2c9490521.

## What and why

Owner's request: the storm of dust one can walk into, first made for a game world, becomes part of the engine.
See `docs/physis.md`, "Weather and lightning" and "Drawing the weather".

- `engine/physis/PhysisWeather.h`: `WeatherBankKind::DustFront`. No new field in the component, so saves and maps of
  before are read as they are. `dustFrontInside`, `dustFrontAt`; `weatherAt()` counts the dust in.
- `engine/render/WeatherVolumes.{h,cpp}`, `WeatherVolumeShaders.h`: `WeatherView::front`, one more block in the same
  full-screen march; `WeatherFall::grains`, sand along the wind.
- `engine/world/PhysisWeatherPresentation.h`: the nearest front, smooth between two ticks; dusk and sand within it.

## Lessons

- The outline is written three times: fixed point (PHYSIS), float (renderer), shader. A change goes into all three;
  `physis_weather_presentation` compares the first two over the whole front, the frame test sees the third.
- Billows are noise of slopes. Folded noise of values draws its square cells on the wall.
- At its edge the eye must not see the unlit heart of the wall: there its colour goes over into that of the air, and
  the wall fades as the veil takes its place.

## Not run

Metal (the text is generated from the same body, never compiled), Mac, Windows, web, phones, speed on a real GPU, the
game client with a map that has a front, Studio, MCP. On llvmpipe it takes up to twice the time of the hurricane.

## Open, in this order

1. Metal and the time of the pass on a real GPU; fewer steps or half resolution if it costs too much.
2. Order by depth with funnels and the hurricane; ground that is not flat; more than one front.
3. Less daylight on the ground and on objects within it; sound; wind of its own.
