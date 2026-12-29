# Fledge, apps: stage 78, links of models and materials when files move

- `apps/editor/fledge/asset_repairs.fdg` decides which links of glTF, OBJ, MTL and DAE files get which new text when files move, finds the
  files that materials and types name, gives materials new paths, and makes a page of the list that shows what hangs together, with its token.
- `apps/editor/fledge/asset_links.fdg`: the files of links are numbered once for both directions (`Graph`); `is_taken`.
- `apps/studio-native/StudioAssetReferences.h` (885 lines, now 719) reads the files, keeps the budgets of the history and writes.

Compared outside of the tree with the C++ from before: 46,000 random projects with models, material files, materials and one to three moves, there and
back, give the same edits, canonical texts, lists and pages. The token of a page is another one: it is only compared with itself. Errors
about too many files or bytes have one text now.

In us, before and now: plan of repairs 200 and 199, the way back 186 and 198, a small page 18 and 19; with 500 materials and 5,500 links:
files that they name 620 and 520, new paths 260 and 300, page of a folder 750 and 570. Very small calls cost 2 to 10 us more.

`StudioAssetTransferTests` pass when built by hand. `tools/studio/test_reference_pin_zoom.py` looks for the rules in Fledge now.

Not run: the full build with this stage, Windows, macOS.
