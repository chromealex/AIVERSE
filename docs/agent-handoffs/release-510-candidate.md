# 5.1.0 candidate, 2026-12-23

- Code: main 27eb30dddd5991eacf1e304bf24ea97526675d11 (squash of the trees, the NEREID sea and the Release fix, version 5.1.0).
- CI 51199106380 at 61ca9c3d92 (same code): 15 of 15 jobs passed, with macOS, the iOS plugins, Windows and determinism across platforms.
- Release dry run 51206909426 (`publish=false`) at 27eb30dddd: every platform built, nothing published. All seven files opened in
  Actions run on this branch: no damaged entry, notices present, no local path in a built file, `scan-paths` ok. Names of folders found in
  packaged sources are made-up examples in tests, comments and notes. SHA-256 of the dry-run files:
  - engine windows 8158a252241deb63a9d5760e365ccfdae9470c70db6198cd690dba445e7ca263
  - engine macos 3a2af3fc61e40f7e10a8b087cb41f4a3e788daa3c6e5b75e8a7b643c2c83e7be
  - engine linux 7cbca2538cd301418967a8f731dee9704816c54c269c8aa4382f8b2c753a0c50
  - sample web 160f4552503cf1c2827423a2cb435088207675049339b6457f0637956b145df2
  - sample ios c2a57f8256a8c4ee2206db89f59ad6c4fb4832e808415e08fb9cbe041d9f2612
  - sample apk f95045ae951076fe62ce22193ea13e4f53b64dc03bc473b3fa07911459750d6a
  - sample aab d4a74277f7225322262a5309081438fddb9a3ff835bba222abf02ee1bba2ac80
- Mac quick passed at 969dc7ec02 (27eb30dddd with the fxBisect fix of main 2d2cccc4b): 1080 passed, 0 failed, 7 skipped
  (`docs/evidence/fxbisect-mac-quick-969dc7ec.json`). The packages were built without that fix: a header function nothing calls.
- Main CI 51205196761 at 27eb30dddd: 12 jobs passed, Windows with the Studio acceptance and the iOS plugins still running.
- This branch holds the release commit: `releases.json` entry, README badges, release contract, next version 5.2.0.
  **Do not land it before the owner approves the release.** The tag goes on the commit that lands it.
- `video-mocap` (MIMIC) is still in progress for 5.1.0: the camera check is the owner's own.
