# cloud-build — initial handoff

Owner: build. Roadmap: build/cloud-build (target 4.2.0, in main 419d4eb7).
Plan: Claude doc "Облачная сборка из Studio — план (4.2.0)", stages C0-C6.
Decision (user 2026-12-12): no AIVERSE servers; builds run on GitHub Actions in the game developer's own
repository (their minutes) or their own runners.
Architecture: reusable `.github/workflows/game-build.yml` (workflow_call) + stub
`platform/cloud-build/aiverse-build.yml` copied into the game repo; editor tool `tools/cloudbuild/cloud_build.py`
over `gh` + `git`; editor core ops cloud_build_* (next); Studio Build panel card (next).
Next: stage C1 commit + self-test run on the PR.
