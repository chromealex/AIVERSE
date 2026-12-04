# Studio asset catalog, 2026-12-04

Revision 282782cb070ae98cb49b5e3265fa4d32ba3edafe on codex/studio-linked-recovery-dec04.
apps/studio-native/StudioAssetCatalog.cpp
apps/studio-native/tests/StudioAssetCatalogTests.cpp

Release Mac build passed. Four CTests passed in 52.83 s (asset transfers,
catalog, session and owner history). The SQLite trigger test rejects writes
to unchanged neighbors and covers swapped paths, changed sizes and removals.
Full scans, metadata validation, GUID collision checks and the schema remain
unchanged. Delete obsolete rows before inserting replacements in one transaction.
No journal format or client API changes. The separate Studio Actions workflow
was disabled on GitHub (422). No external Studio platform result claimed.
Next document the measured scope, verify the manifest and run the Mac quick gate.

One run per revision with the same fixture. Transport polling and filesystem
load affect these times. Do not infer a speedup ratio from these samples.

Before 31 history calls, median 13.78 ms. catalog 232.473 ms, move_commit 2232.48 ms, delete 2518.23 ms, trash_restore 1153.52 ms
After 31 history calls, median 13.50 ms. catalog 118.4 ms, move_commit 1241.86 ms, delete 1323.97 ms, trash_restore 588.282 ms

```
Indexed 4096 files in 32 folders
Linked studio_owner_history 12.526 ms
Linked studio_owner_history 13.9445 ms
Linked studio_owner_history 14.0218 ms
Linked studio_owner_history 13.9432 ms
Linked studio_owner_history 13.342 ms
Linked studio_owner_history 15.1953 ms
Linked studio_owner_history 13.4293 ms
Linked studio_owner_history 13.6357 ms
Linked studio_owner_history 13.5015 ms
Linked studio_owner_history 0.096125 ms
Linked studio_owner_history 12.6201 ms
Linked studio_owner_history 13.8683 ms
Linked studio_owner_history 12.1038 ms
Linked studio_owner_history 11.9578 ms
Linked studio_owner_history 0.225292 ms
Linked studio_owner_history 13.9493 ms
Linked studio_owner_history 15.1745 ms
Linked studio_owner_history 11.7161 ms
Linked studio_owner_history 12.4524 ms
Linked studio_owner_history 13.1097 ms
Linked studio_asset_catalog 118.4 ms
Linked map_set 16.0413 ms
Linked rules_set 55.231 ms
Linked studio_asset_history 0.040583 ms
Linked studio_asset_meta_patch 881.505 ms
Linked rules_set 43.6304 ms
Linked studio_asset_history 12.9722 ms
Linked studio_asset_folder_create 1032.52 ms
Linked studio_history_capabilities 15.0356 ms
Linked studio_asset_history 13.9075 ms
Linked studio_asset_folder_create 1060.21 ms
Linked studio_asset_history 13.9644 ms
Linked studio_asset_move_preview 328.858 ms
Linked studio_asset_move_commit 1241.86 ms
Linked studio_asset_history 13.6226 ms
Linked studio_agent_history_list 14.0001 ms
Linked studio_agent_history_step 1012.59 ms
Linked studio_agent_history_list 14.0117 ms
Linked studio_agent_history_step 1013.1 ms
Linked studio_asset_history 13.8707 ms
Linked studio_asset_recovery_storage 14.2125 ms
Linked studio_asset_trash_list 14.2906 ms
Linked studio_asset_dependencies 260.686 ms
Linked studio_asset_delete 1323.97 ms
Linked studio_owner_history 0.151 ms
Linked studio_owner_history_step 854.778 ms
Linked studio_owner_history 12.6498 ms
Linked studio_owner_history_step 887.199 ms
Linked studio_asset_trash_restore_review 134.055 ms
Linked studio_asset_trash_restore 588.282 ms
Linked studio_asset_recovery_quota_set 18.1124 ms
Linked studio_owner_history 13.5064 ms
Studio large linked history PASS
```
