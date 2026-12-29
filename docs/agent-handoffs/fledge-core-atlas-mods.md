# Textures of atlases and the file overlay of mods in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/texture_library.fdg`: the list of an atlas as values, pages and single files as textures (`on_gpu` works on a `gpu.Gpu`, `library` on any
  functions), corners and points of a texture, pictures put together again. Files are read by std `image`, not by stb_image of the engine.
- `engine/fledge/mods.fdg`: `mod_set` (what `resolve` gives as text), `read` (the file of the game with what the mods do to it), `started_for`.
- No new functions for C++. The old files stay until their callers are Fledge, see `docs/fledge/core.md`, "Ready, waits for its callers".
- Checked beside the old C++ in one program (old classes against `TraceDevice`, the module against another one through `DeviceDoor`): 8,000 random atlases
  and 2,000 sets of mods, 228,000 steps, 0 differ. Among them lists and pages that are damaged or missing, turned regions, meshes, sheets, PNG, JPEG, TGA,
  `.rtex`, a device that refuses. The order in which `clear` gives textures back may differ.
- Std `image` also opens BMP, GIF, PSD, HDR and PNM, which the old decoder refused.
- Not run: `nemi_tests`, speed, a real frame.
- Next: `engine/scene`.
