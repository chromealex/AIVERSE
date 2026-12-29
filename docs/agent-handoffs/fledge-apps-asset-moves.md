# fledge-apps, stage 53: moves of files in Studio, import settings

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-launch.md, target `6.0.0`.

- `apps/editor/fledge/asset_moves.fdg`: which names and paths are allowed, pairs with the trash, replacements, where a file is after moves
  at once or one after another, paths within paths, and the states of a chain by which Studio finishes or takes back an interrupted one.
  `StudioAssetTransfers.cpp` and `StudioMoveJournal.h` keep the files, digests, journals and reviews.
- `apps/editor/fledge/asset_settings.fdg`: kind of a file, its usual settings and allowed values. `StudioAssetCatalog.cpp` keeps the index.

Results (Linux container, GCC): 72000 random questions to the C++ and to this code: the same ones are allowed, with the same answers; of the
refused chains 1094 name another of their faults, because all paths are checked before the first look at files. The tests
`nemi_studio_asset_transfer_tests`, `nemi_studio_move_journal_tests` and `nemi_studio_asset_catalog_tests`, linked by hand, pass.
`tests/fledge/asset_moves.cpp` has a digest (85adf523a3e6bc0d). Times before and now: states of a chain of 64 moves 1.4-1.9 and 0.35-0.56 ms,
a path 0.9 and 0.16 us, kind of a file 0.22-0.35 and 0.22 us; where 32 files are after 64 moves 2 and 11 us, once for a chain, whose check
as a whole got faster.

NOT RUN: the full build and CTest of this stage, Studio itself, `nemimcp`, MSVC, macOS.
