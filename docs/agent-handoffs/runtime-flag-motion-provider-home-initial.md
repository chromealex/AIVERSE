# Runtime flags: list AIVERSE_MOTION_PROVIDER_HOME

Base: main at ab5e40d39e. Branch `fix/runtime-flag-motion-provider-home`, code commit f87e51cbab.

## Problem

Commit adb48259aa added a read of `AIVERSE_MOTION_PROVIDER_HOME` in `apps/editor/core/MotionDirectorOps.cpp` (line 146), the folder with Motion Director external providers (`*.provider.json`). The flag was not added to the catalog `tools/flags/runtime_flags.json`. The CI job "Layer dependencies" fails on main and on every PR at step `python3 tools/flags/runtime_flags.py`:

```
RUNTIME FLAG: unlisted AIVERSE_ literal AIVERSE_MOTION_PROVIDER_HOME (apps/editor/core/MotionDirectorOps.cpp:146): add it to tools/flags/runtime_flags.json
RUNTIME FLAG: docs/runtime-flags.md is stale: run python3 tools/flags/runtime_flags.py --update
```

Example failing run: https://github.com/chromealex/AIVERSE/actions/runs/49137135613 (job "Layer dependencies").

## Change

- `tools/flags/runtime_flags.json`: `AIVERSE_MOTION_PROVIDER_HOME`, area `apps/editor`, summary "Motion Director external providers' folder (*.provider.json)".
- `docs/runtime-flags.md`: regenerated with `python3 tools/flags/runtime_flags.py --update`. It also lists `MotionDirectorOps.cpp` as a reader of `AIVERSE_STUDIO_SAFE_MODE`, which that file already reads.

No code change.

## Verification

Local, after the change:
- `python3 tools/flags/runtime_flags.py`: `runtime flags: 362 listed, 0 problems`.
- `python3 tools/layers/check_layers.py`: `layers: OK`.
- `python3 tests/layers_subsystems_test.py`: `OK`.

## Not run

- CI on the PR branch.
- macOS and the Mac quick gate (no native code changed).

## Next step

Check that "Layer dependencies" passes on the PR, then mark the PR ready for review.

## Mac integration for 4.1.0, PR #564

Branch `feature/aiv564_release41`, tested commit `9d63dc5bbc51fb06a6b07faec763f925bfb8230a`.
Scope: tools/flags/runtime_flags.json, docs/runtime-flags.md, docs/agents/feature-policy.json. Regenerated `docs/devlog/live/site.json` from the combined roadmap.
No public API or save format changes.

Command: `bash -ec python3.12 tools/flags/runtime_flags.py && python3.12 tools/layers/check_layers.py && python3.12 tests/layers_subsystems_test.py && python3.12 tools/site/build.py check`.
macOS arm64, Python 3.12: 362 flags, no problems, layers OK, 8 subsystem tests passed and the site check reported 253 entries with no errors. Catalog-only change. No provider or GPU runtime was exercised.
Evidence: `docs/evidence/pr564-mac-41.json`. Next: strict compliance and Mac quick on the final combined tree before publication.
