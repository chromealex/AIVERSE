# Player mods and texture atlases in Fledge

- `engine/fledge/mods.fdg`: manifests, versions, permissions, signatures, order, conflicts, merge patches, twins, mod.json for a new mod and
  the list of its files. `engine/mods/Mods.{h,cpp}` keeps the result; it is JSON (`ModSet::report()`), so `ModState`, `Manifest`, `UserOrder`
  and `Ed25519.*` are gone. The Studio operations and the client use the same calls.
- `engine/fledge/atlas_pages.fdg`: what `AtlasFormat.cpp` did. The reader of pages keeps its cache in C++ (`ImageSource`).
- Checked against the old C++: 30 mods with 3000 files gave the same report, identity and rules; 20 000 outlines, 8 kinds of pages, 20 000
  pictures and 40 000 damaged lists of atlases the same bytes (the old reader threw for numbers such as `12-`, the new one refuses the list).
- Difference: `mods_resolve` with only `disabled` now keeps the order of order.json and uses the given list; before the list was ignored.
- Measurements: `docs/fledge/core.md`. Not run: `mods_mcp`, Studio, Windows, macOS, phones, web.
- Still C++ here: `ImageDecode.cpp` (stb_image, the same in six other places) and `TextureLibrary.*` (the graphics API is C++).
