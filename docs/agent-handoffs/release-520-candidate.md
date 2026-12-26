# 5.2.0 candidate, 2026-12-26

- Code: branch `5.2.0`. The version bump follows c8f3f881a2 and the merge of main 4b4a1662ab (#703).
- CI 51882173989 at c8f3f881a2: every job passed, 15 with determinism across platforms. Windows MSVC: 1111 tests, none failed;
  `agent_work_copies` passed 50 repeats after its fix.
- Mac quick at c8f3f881a2: 1126 tests, none failed, 7 skipped.
- CI 51907628405 at 1b5a0b8620 (version 5.2.0): 15 of 15 jobs passed. Android plugins and Linux arm64 passed on a rerun: Maven Central
  answered 429 and the package catalog 503 the first time. Windows MSVC: 1111 tests, none failed.
- After c8f3f881a2 only the site (#703), the version number and release texts change.
- Notes: draft in `release-520-preview.json`. It becomes the entry of `docs/devlog/releases.json` in the release commit, with
  `date`, `tag` and `commit`. The fields `verified` and `known` of the draft are for the text of the GitHub release.
- Known issues: `release-520-known-issues.md`.

## Decided by the owner

- The parallel gameplay tick (#699) and the Renderer3D modules (#702) are in 5.2.0.
- The common match (aiv530) and finger animation from video (`video-mocap`) wait for a later version.

## Packages

Release dry run 51907625713 (`publish=false`) at 1b5a0b8620: every platform built, nothing published. All seven files read in full: no
damaged entry, no local path in a built file. The samples and the Mac game app carry `THIRD_PARTY_NOTICES.txt`; every engine archive
carries `docs/third-party-notices.md` and the license files of the third-party sources. The engine archives carry old Windows CI logs from `docs/evidence` with
folder names of the GitHub machine. SHA-256 of the dry-run files:

- engine windows 1da89acd02bb2ffa917935e10aa5173ac735dc768192a2c23d4cd87ade6188b3
- engine macos 38ff78e09c589b242cc50574087ae81b7168ef1719efbbf6e0eb93567f89d6d2
- engine linux 554bf1a59256749452d1011980236adaddc05cd81945a81da00e2e3ff60f1264
- sample web 4d48b5bdb9858f6eb3b1c02f8b24d4e83e7ed6808c935cc9dd142d320ab93cb1
- sample ios 2f7bc41c8b8010e8df837ae7aa8bd4283bcb4485ab9bccbb14947955d8af1e8f
- sample apk 7cdcec9600d4c8723673530cb0ff3ee059718b85656755952a2f89c5780b5bce
- sample aab f653359f35ccc632c3515627aa7f0ec52ff48a6e11f729c1d3a22d9809039322

## Frame times around the Renderer3D modules

`aiverse_renderbench`, Release arm64 on one Apple silicon Mac, c4f8163f80 (before) against ac25fbf537 (the tree of #702). Six scenes, six
runs of 300 frames per build in alternating order. Medians of GPU ms, before and after:

| Scene | Before | After | Change |
| --- | --- | --- | --- |
| low-05 | 1.938 | 1.934 | -0.2% |
| mirrors-03 | 39.86 | 39.77 | -0.2% |
| museum-00 | 28.28 | 28.51 | +0.8% |
| museum-03 | 32.85 | 32.84 | 0% |
| museum-05 | 41.50 | 42.41 | +2.2% |
| water-05 | 38.80 | 38.87 | +0.2% |

Runs of museum-05 span 38.6-48.2 ms before and 38.8-47.7 ms after, so its change is inside the spread. CPU encode changed by -0.5% to
+2.0%, also inside the spread. No measurable difference.

## Release

- The owner approved the release on 2026-12-26: merge into main, tag v5.2.0, packages on GitHub, site.
- Main: 80d2d1b65a is the squash of branch 5.2.0. The release commit follows it and carries the tag. Main #704 (redirects of old site
  addresses) came after the tested commit; engine, libraries, modules, apps and platform are unchanged since 1b5a0b8620.
- #705 (light net and shore of the spectral sea) is not in 5.2.0: it was opened after the checks and has no Metal or Vulkan run yet.
- `video-mocap` has no version now. Next version in `releases.json`: 6.0.0.

## NOT RUN

Client on an x86_64 Mac; speed on phones; a network match with the parallel tick; frame times on Windows; starting the dry-run packages by hand.
