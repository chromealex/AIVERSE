# 5.2.0 candidate, 2026-12-26

- Code: branch `5.2.0`. The version bump follows c8f3f881a2 and the merge of main 4b4a1662ab (#703).
- CI 51882173989 at c8f3f881a2: every job passed, 15 with determinism across platforms. Windows MSVC: 1111 tests, none failed;
  `agent_work_copies` passed 50 repeats after its fix.
- Mac quick at c8f3f881a2: 1126 tests, none failed, 7 skipped.
- After c8f3f881a2 only the site (#703), the version number and release texts change.
- Notes: draft in `release-520-preview.json`. It becomes the entry of `docs/devlog/releases.json` in the release commit, with
  `date`, `tag` and `commit`. The fields `verified` and `known` of the draft are for the text of the GitHub release.
- Known issues: `release-520-known-issues.md`.

## Decided by the owner

- The parallel gameplay tick (#699) and the Renderer3D modules (#702) are in 5.2.0.
- The common match (aiv530) and finger animation from video (`video-mocap`) wait for a later version.

## Left

- Dry run of the Release workflow with `publish=false`, and a check of its seven files.
- Frame times before and after the Renderer3D modules.
- After the owner's approval, the release commit: `releases.json` entry and `next`, README badges, release contract, `video-mocap`
  moved off 5.2.0 in `systems.json`, live feed. Then main, the tag and the site.

## NOT RUN

Client on an x86_64 Mac; speed on phones; a network match with the parallel tick.
