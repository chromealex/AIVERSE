# fledge-render — lamps and distances of LumaWeave

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-gi.md, landed together with it.

- `luma_lights.fdg`, `moving_lamps.fdg`: limits of a view, pace of the card, reference of the light at a place, rows for the card, lamps for small
  devices, lamps that move. C++ that is left: `engine/render/fledge/{LumaLights,MovingLamps,LampCells}.cpp` (the last one was `LumaWeaveLights.cpp`).
- `distance_tree.fdg`: the nearest triangle of a scene that moves. C++ that is left: `DistanceTree.cpp`.
- `surface_table.fdg`, `card_hits.fdg`, `encode_signed` in `distance_bricks.fdg`: abilities of headers that nothing called. 20 headers are gone.
- `nemi_fledge` may not need `nemi_engine`: a file there that uses `Json` or a class of the engine must not also hold what a small program needs, or
  the program does not link. That is why `MovingLamps.cpp` is a file of its own.
- Next: ambient occlusion without the device (`LumaWeaveHybridAo*.h`), rows of shadow casters (`LumaGpu*Packet.h`), then what calls the device.

Results: docs/agent-handoffs/fledge-render-gi.md.
