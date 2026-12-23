# 5.1.0 candidate, 2026-12-23

- Code: main 27eb30dddd5991eacf1e304bf24ea97526675d11 (squash of the trees, the NEREID sea and the Release fix, version 5.1.0).
- CI 51199106380 at 61ca9c3d92 (same code): 15 of 15 jobs passed, with macOS, the iOS plugins, Windows and determinism across platforms.
- Release dry run 51206909426 (`publish=false`) at 27eb30dddd: Windows, Linux, web and Android packages built; macOS and iOS still running
  when this was written. The archives cannot be downloaded from the cloud container.
- Main CI 51205196761 waits for the run before it. Only main runs the Windows Studio acceptance.
- Mac quick NOT RUN: queued on the Mac.
- This branch holds the release commit: `releases.json` entry, README badges, release contract, next version 5.2.0.
  **Do not land it before the owner approves the release.** The tag goes on the commit that lands it.
- `video-mocap` (MIMIC) is still in progress for 5.1.0: the camera check is the owner's own.
