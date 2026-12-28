# NEREID spectral sea: wind waves, surf and the view from under water (2026-12-22)

Opt-in for one `shape: "infinite"` body per world. Presentation only: no ECS, save, checksum or sampling change. A scene that
does not ask for it draws the same wave mesh with the same six sines as before.

```json
{"id": 1, "kind": "ocean", "shape": "infinite", "surfaceY": 0, "bottomY": -200,
 "waves": {"mode": "spectral", "wind": 9, "direction": 30, "swell": 1, "clarity": 0.8, "gravity": 9.81, "seed": 1}}
```

| Key | Range | Meaning |
| --- | --- | --- |
| `mode` | `sines`, `spectral` | `sines` is the wave mesh, the default |
| `wind` | 0..40 m/s, 7 | mean wind; 0 is a mirror |
| `direction` | degrees, 0 | where it blows to: 0 along +X, 90 along +Z |
| `swell` | 0..2, 1 | share of the long waves from far storms |
| `clarity` | 0..1 | 0 green coastal water, 1 blue ocean; left out: by the depth |
| `gravity` | 0.1..40 m/s2, 9.81 | low gravity: long slow waves |
| `seed` | integer, 1 | another sea of the same kind |

## What is drawn

- **Waves.** Spectrum of Elfouhaily et al. (1997) and a swell, summed by an FFT on the GPU in five bands from 2.3 km to 1 cm.
  Every band always moves; one shows when its waves are wider than a pixel, until then the light sees it as roughness. So
  coming closer only adds. The sea repeats after 1024 s.
- **Shore.** Water stands wherever the ground lies below the sea, to the pixel. Waves lose height over a shoal, surf runs up
  the beach. The bed is seen bent and absorbed colour by colour, with the light the waves gather on it.
  A bed lies in a net of light only as deep as a wave brings its light together: the deeper it is, the longer the shortest wave
  that `seaCaustic` still takes (three hundredths of the depth). With all of them the rays have crossed on the way, and the
  net tears into bright sheets with hard folds, as a crumpled film over the bed.
- **Light.** Mirror of the scene's sky (fog colour to zenith, `Lighting`), glitter of the sun from slopes too small to see,
  foam on steep crests and in the surf.
- **Under water.** The surface from below with the round window of the sky, daylight that fades with depth, haze of the water.
  `NereidUnderwaterView` of such a body has no absorption and no blend: PRISMA must not dim the water twice.

## Parts

| File | Job |
| --- | --- |
| `engine/render/NereidSeaSpectrum.h` | the start spectrum of a wind, a step a frame |
| `engine/render/NereidSeaWaves.h` | transform, sheets of displacement and slope; `sea_transform.fdg`, and `sea_waves.fdg` for other shaders |
| `engine/render/NereidSeaHeight.h` | the largest of the same waves summed on the CPU, for what rides on them (SSE/AVX2/NEON by `Simd.h`, same bits) |
| `engine/render/NereidSea.h` | the picture: grid, shore, light, under water. Knows no scene: `SeaHost` gives the shaders with its air, ground heights |
| `engine/world/NereidSeaScene.h` | host for `Renderer3D`: camera, `Lighting`, the opaque picture and its depth |
| `engine/render/shaders/sea_*.fdg` | the shaders in Fledge, one text for every backend: `sea_surface` the picture, `sea_bed` the ground around the eye, `sea_lens` the eye and the ground it sees, `sea_light` light in the water, `sea_scene` the programs for `Renderer3D` with its air |

`WorldScene` draws it by itself. Ground heights for the shoal come from the procedural forest terrain or from
`WorldScene::setNereidSeaBed(x, z, step)`; without them depth is read from the picture, then waves in the shallows keep their
height. `GameView` (games with a height map) uses the map's ground.

When the wind changes, on a planet from belt to belt, the new spectrum is worked out over some twenty frames and the old sea stands until then.
`instant` does it at once. Another planet, level or gravity shows no old waves.

A host with its own renderer and depth, or a planet seen from orbit, uses `NereidSea` directly: `SeaModel` takes a radius, and
without `ownWind` trade winds, westerlies and polar winds follow the latitude. A sheet of the ground (colour, height over the
sea) instead of the picture works at any distance. Things that swim in it use the modules `sea_lens` and
`sea_light` for the same light, with what `NereidSea::bind()` gives.
The air is a part of the host's shaders: it copies `sea_scene.fdg`, or `sea_even.fdg` for a sheet of the ground, puts its own air there and makes
the header with `tools/fledge/shaders.py`; `SeaHost::shaders` takes the programs. A depth of its own goes into its copy of `sea_space.fdg`.
`NereidSea::thin(1)` makes the water thin and lit from above, to show a whole wreck: a drawing, not the sea as it is, so say so
beside the picture. `litDepth()` is then the depth whose light is drawn, `depth()` stays the true one.
A sheet holds 60000 where no ground is seen. Close under the horizon that is common over the deep, and an island under the horizon shows
through there too: neither tells of a shore, the water reaches its horizon.
Where land reaches past the horizon the sea neither moves its waves nor draws, provided the host gives heights of the ground.

`NereidSeaScene::heightAt(x, z)` is for cameras, spray and sound. **Buoyancy still rides the ECS waves** (`WaterWaveComponent`),
floats of the GPU never enter the simulation.

The sea learns the ground around the eye from `SeaHost::heights` and asks again all the time, as finer ground may come. Where a place by
the water has changed, the two finest levels are told anew at once, from the eye outwards, 2.5 ms a frame. Until that is done the mesh
does not carry the picture of a beach: part of it lay on the old ground, part on the new one, and water stood up between them as a jagged wall.
Where nothing has changed a frame asks 256 places, 48 of them in these two levels.

Waves need water to run over. `NereidSea` looks from every cell of the bed around the eye twelve ways, up to 40 km, until land
stops it: waves grow as the root of that way. A pond and a lagoon behind a narrow mouth have ripples only, and surf breaks where
the waves of an open sea arrive and the bed rises away from it, not in rings round every hole. `open(place)` tells the share.
It needs `SeaHost::heights`. Swell bent round a headland is not computed.

`SeaHost::ice` may tell the share of the water under ice round a place. Waves and surf die out some hundred metres behind the edge of
whole ice, sooner or later with its share, and open water between floes only ripples. The sea draws no ice.

The feature `murk` of a host's shaders: g of `SeaFrame::marks` is how thick the water stands at a pixel, 0..1: silt, algae or peat. Such water hides its bed within a few
metres and has the colour of the sheet there, so a host paints the bed under thick water in the colour of that water. A host whose sheet is the picture
of the scene (`sees`) gets the colour of silt.

`water()`: what the water round the eye was measured to be, metres of sight and colour. A diver then sees tens of metres in a clear sea, less than one in
thick silt, green among algae, brown to black in peat. Without it the clarity goes by the latitude and the depth.

The front of a breaker is as wide as three points of the mesh or wider, so far fronts are rounder and then flat; the shader of the pixel keeps the
thin line of light and foam. Surf follows the smooth bed, land over 1.2 m counts as 1.2 m.
A crest in front of the beach has no bed of its own behind it: the bent ray meets dry land there, so the bed comes from the depth the host
gives, or the water of the crest would vanish and grey sand show through.

**Run-up.** Where a front comes to the edge of the still sea its water goes on up the sand and falls back, `seaSwash()`: fast up, slower back, over when
the next front comes. `seaReach()` is the mean height, some five metres of way on a beach of any slope, none up a wall, less where fewer waves arrive.
The mesh of the sea lies there close over the ground, and the pixel is worked out for the ground behind it: `beach()` lays a film of water, foam that rides
on it, wet dark sand and its mirror over the picture, so shadows of the ground stay. It needs heights of the ground and works with a sheet or the depth alone.
From an eye a hand over the sand that carrier hung before the still sea like a slanting pane of glass. The water seen through it is now worked out where the ray meets
the still sea, and within 500 m the last pixel of water against the ground is partly covered instead of cut, when the sheet of the ground has the size of the picture.
Where the run-up is millimetres high, behind a bank, the mesh does not carry it and stays the water of the swell: a flat bank at the level of the sea was flooded cell by cell of the mesh.
The film does not push things and `heightAt()` does not know it. Fronts are spaced for a beach of 3.5 in a hundred on every shore.

**Far water.** The ray that meets the sea flatly meets the bed far behind that place. So from 200 to 500 m on, depth, colour of the bed and silt are taken where the picture shows the
bed right under the water, `seaUnder()`: three steps down the picture along the vertical. Where an island hides it the bed the ray meets stands in, and no point of land far before the water counts as its
shore, `farPoint()`: the sides of a rock wore white dashes of surf that belonged to nothing. A point of the picture whose own ground stands
far before the water stays dry, `landBefore()`. Where the run up the sand fades out behind a bank, sand above the waves is dry in every pixel: the mesh over it is
only half lifted there, and its cells stood on the beach as dark teeth.
High land a little before the water is no shore of it either, from 80 m on. On a wall, and
where the picture goes from a rock to the water behind it, there is no surf: the shallows there are a line thinner than a pixel, and it was drawn as white dashes.
The share of the waves behind an island (`fetch()`) looks along twelve ways; cells beside each other take other ways and other steps, and `evenOut()` gives the
mean of four by four of them. With the same twelve ways in every cell the share jumped by a third from one cell to the next: steps in the edge of the sea, dark bands on it.

## Limits

- One sea per world, `infinite` only. Lakes and rivers keep the mesh.
- Wakes and rings of `NereidRippleField` are not drawn on it, nor `style` colours, ripple tiles and tides other than the lift.
- An orthographic camera and a renderer that takes no opaque picture fall back to the wave mesh.
- Breakers do not curl over. Currents do not bend the waves.
- WebGPU: a game's WGSL pack must be recorded again after the switch, else the page goes back to WebGL2.
- Phones (`isWeakMobileGpu`): 128 points a band instead of 256, half the sectors, the transform every second frame. Not measured
  on a device yet.

## Speed

M3 Ultra, Metal, Release, 2560x1440, HDR, `--bench 2560 1440 200` twice, whole frame with the wait for the GPU, best frame (the
machine was shared, means are not usable): no sea 0.9 ms, wave mesh 1.3 to 1.6 ms, spectral sea 4.0 to 4.5 ms, under water 3.9 to
4.8 ms; with the waves held still 2.5 to 2.8 ms, so the transform takes about 1.6 ms. CPU share 0.4 to 0.5 ms.

Another wind, 256 points, shared Linux x86-64: 107 ms in one frame before 2026-12-25, now about 30 ms over 19 frames. In WebAssembly about 126 ms
before, now about 40 ms with 4 to 8 ms in the longest frame.

## Checks

- `ecs_nereid_spectral_sea_test`: shader rewriter, SIMD bits, manifest, one owner of the water before the eye; the spectrum
  in steps against the whole and the numbers before it, change of wind, planet and clarity.
- `nereid_sea_renderer` (Vulkan on Linux, Metal on macOS), `nereid_sea_gles` (`NEMI_GLES_CAPTURE_GPU_TESTS`): whole
  `Renderer3D` frames in LDR and HDR over a beach, from above and under water, CPU heights against the sheets of the GPU
  (tolerance 0.15 m, measured 0.096 m), the wave mesh still drawn when not asked. `--still` writes a frame, `--bench` times it.
