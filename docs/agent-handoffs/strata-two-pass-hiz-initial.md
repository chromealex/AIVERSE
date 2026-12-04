# Two-pass Hi-Z delivery
In progress on codex/strata-hiz from 386f44a1d. Extend Renderer3D Metal GPU indirect commands and LumaWeave depth levels. Verify cold start, history, disocclusion, conservative rejection and no duplicate raster. Tests pending.

Performance follow-up from 4607f8812. Pack compatible ordered static instances on Metal, preserve both tests and verify A/B/A pixels, timing and memory.

Regression follow-up from a6a406bb3. Validate compacted GPU LOD rows and draw ranges against unbatched commands, including temporal depth recovery. Profile CPU submission against instanced controls.
