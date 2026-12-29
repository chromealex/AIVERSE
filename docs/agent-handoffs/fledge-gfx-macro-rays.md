# Rays of MACRO through fine relief in Fledge

- New: `relief_heights.fdg`, `relief_models.fdg`, `relief_frame.fdg`, `snow_coat.fdg`, `texture_run.fdg` in `engine/fledge`. Changed:
  `relief_graph.fdg` (`room_for_steps`), `live_looks.fdg` (draws graphs with `texture_run`). The numbers for the shader (`pack_heights`, `pack_both`)
  are those of `macro_optics.fdg`, compared here.
- With this all calculations of `engine/render/Macro*` are in Fledge. Nobody calls the new files yet: the headers stand in "Ready, waits for its
  callers" of docs/fledge/render.md, what each file does in "Fine relief that rays follow".
- Compared with the C++ of 71045111d8 by programs outside the tree, counts in render.md, all the same. Module tests pass.
- Found on the way: when two surfaces have one owner, only the first one counts for clusters that are kept.
- Not tried: a real graphics card. Not measured: speed. Not built: the whole engine after this stage.
- Left of MACRO: `Renderer3DMacro.h` and the callers in the renderer (thread of passes), `TerrainControlMacro*`, `GeometryClipmapMacroReplay.h`.
- Next here: the next free part of docs/fledge/render.md, shadows of the sun first.
