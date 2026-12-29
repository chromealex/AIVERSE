# Virtual sun shadows for a host's own shaders

`engine/render/SunVirtualShadows.h` (`nemi::render::SunVirtualShadows`) gives a scene that is drawn with
shaders of its own the virtual sun shadow maps of Renderer3D: a clipmap of 8 levels, 128 x 128 pages each, a page
of 128 x 128 texels, from 7 mm to 0.94 m a texel. It needs no Renderer3D, works in doubles on a planet and runs on
WebGL2, OpenGL ES 3, desktop GL, Vulkan and Metal: every device with `supportsPersistentDepthAtlas()`.

Nothing is baked. A page is drawn when the picture asks for it and stays while it is seen and nothing in it changes.

```cpp
SunVirtualShadows shadows;
SunVirtualShadowsConfig config;            // pages in the pool, pages a frame, reach, sun step
if (!shadows.initialize(dev, config)) {}   // keep the ordinary shadow map

// every frame, outside passes, after beginFrame()
SunVirtualShadowsFrame frame;              // eye (doubles, metres), axes of the scene, sun, metres in a unit, size of a pixel
if (shadows.begin(dev, frame)) {
    shadows.changed(place, radius);        // still things that came, went or changed
    shadows.render(dev, drawStill, movers, drawMoving);
}
// main pass
shadows.bind(dev, atlasSlot, tableSlot, uniformSlot);
// after it, with the depth of the picture
shadows.request(dev, sceneDepth, viewProj);
```

The host's callback gets a `SunVirtualShadowRegion`: a rectangle of the light's plane, up to 8 x 8 pages. It draws
its casters with `region.clip` and an ordinary depth-only pipeline; `region.touches(centre, radius)` leaves out what
cannot cast into it. The viewport and the scissor are set. `false` means "not ready": the region is drawn again later.

The shader of the scene is written in Fledge and has `use sun_own` (`engine/render/shaders/sun_own.fdg`):

```
@slot(1) own: sun_own.Own, @slot(3) picture: texture2d, @slot(5) table: texture2d_array   // the slots given to bind()
let lit = sun_own.light(own, p, n, -1.0, picture, table)  // p from the eye in units of the scene; -1: no page yet, use your fallback
```

## Rules for the host

- Tell of every change of still casters with `changed()`: loaded tiles, another level of detail, things that depend on
  the eye. A page keeps its old depth otherwise. Animation of still things (wind) must stand in these draws, because
  neighbouring pages are drawn at different times.
- Whatever moves goes into `drawMoving` and must lie inside one of the `movers`. Only pages under movers are drawn
  again, over the kept depth of the still things. `config.moving = false` saves the second atlas.
- The casters must not depend on where the camera looks, only on where it stands.
- Bind every frame, also when `render()` returned false: the block then says "nothing" and the shader gives the fallback.
- A scene that squeezes its depth gives `config.asks`, a program that asks for pages with its own way from the depth back to the true
  place: three lines around `sun_own.shown` and `sun_own.wanted`, as `squeezed` in `engine/render/shaders/page_probe.fdg`.
- The slots are the host's. Two textures and one uniform block are used.

## What it does by itself

- The page of a pixel is as fine as the pixel. When the picture asks for more pages than the pool holds, all of it
  reads coarser ones and returns to finer ones when there is room. Pages of the coarsest level cannot become fewer:
  when the view to the horizon asks for too many, the least seen of them give the fallback and the ground at the eye
  stays fine.
- The sun moves in steps of `sunStepDegrees`. The next step is filled beside the shown one and replaces it when it is
  whole. The same is done when the eye has gone far from the origin of the pages.
- The coarse levels round the eye always stand, so a quick turn finds shadows there.
- The answer of a slow GPU stays in use for 60 submissions.

## Cost

Measured in the check of this feature (three pools, a 480 x 270 picture, software rasterisers):

| Pages | GPU memory, still and moving | CPU of the class a frame, WebAssembly |
|---|---|---|
| 1024 | 145 MB | 1.5 ms |
| 256 | 49 MB | 1.4 ms |
| 96 | 29 MB | 0.5 ms |

In a planet scene with forest, grass and a city (Chrome, WebGL2, 1920 x 1080, M3 Ultra shared with other work, 240 frames each, taken in turn with
nested live maps of the same page) the frame is 1.5-3.9 ms longer at five places and the same at the sixth; the main thread takes 3-4 ms more. The GPU was
busy, so its own time says nothing yet. No per-frame `getError`, `getParameter` round trips or
`checkFramebufferStatus` in WebGL2 come from this class.

## WebGL2 changes of the GL backend

- `supportsPersistentDepthAtlas()`, `drawIndexedChecked()`, `setPipelineChecked()` and `PipelineDesc::depthAlwaysWrite` work on GL.
- `readTextureAsync()` works on WebGL2: a pixel pack buffer and a fence, for RGBA8 render targets.
- A pass with at most one colour and one depth texture keeps its framebuffer and asks once whether it is complete.
- Renderer3D's own VSM requests keep refusing on GL, as before.

## Checks

`sun_virtual_shadows_gles`, `sun_virtual_shadows_vulkan`, `sun_virtual_shadows_metal`: the same scene (a planet far from
the origin, turning axes, boxes of many sizes) is compared pixel by pixel with rays traced on the CPU while a
thing moves, appears and goes, the sun is dragged, the eye walks 40 m, jumps 2 km and looks from a hill to the horizon. The same source built with
Emscripten runs in a browser.
