# fledge-apps, stage 1: links in files of models, the library of the editor

Owner: apps. Branch `claude/project-thread-cysi54`, on top of `claude/project-thread-85kgdi` (20679050), target `6.0.0`.

- `apps/editor/fledge`: a second Fledge library, for Studio and the editor. Games do not carry it. Target `nemi_editor_fledge`,
  C made by the same `tools/fledge/generate.py`. See docs/fledge/apps.md.
- `apps/editor/fledge/resource_repair.fdg`: GLB headers and their JSON, slots of OBJ and MTL files, new values in them, hex, XML
  escapes, the order of names as UTF-16. Behind `StudioModelRepairBytes.h`, `StudioTextResourceRepair.h` and
  `StudioAssetReferences.h`; the JSON and the reading of files there are still C++.
- The Studio tests asset_transfer, move_journal and asset_catalog now also build and run on Linux.

Results (Linux container, GCC, Release):

- The C++ before and Fledge with the same input, 3 runs of 1000000 random files: no difference, except which of two faults the
  message names when a GLB has broken JSON and a broken table of chunks.
- `fledge test`: 5 of 5. `nemi_fledge_resource_repair_tests` gives the digest that the C++ gave.
- `nemi_studio_asset_transfer_tests`, `nemi_studio_move_journal_tests`, `nemi_studio_asset_catalog_tests`: pass.

NOT RUN: Studio itself, the speed, WebAssembly, MSVC with the second DLL, the package for Windows, macOS, iOS, Android.

Next: docs/agent-handoffs/fledge-apps-match-rules.md.
