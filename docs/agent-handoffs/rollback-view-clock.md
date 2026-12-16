# Network presentation clock and Lua follow cameras

Branch `codex/rollback-view-clock`, owner network and client presentation.
Base main cec3f65ba501b99f70aa7642b6494677e40be8cb. Also reproduced by source
inspection in v4.2.0. The game used in the original report is external.

## Plan

Use the current rollback accumulator for network rendering only. Clamp
backlog without extrapolation. Keep simulation checksums and tick scheduling
unchanged. Bind the existing view.visual_position reader to the interpolated
and predicted scene, excluding invisible and remembered positions. Test
20 Hz ticks at 60 Hz render cadence, rate changes, waits and corrections,
plus Lua camera samples and visibility. Publish no external project code.
