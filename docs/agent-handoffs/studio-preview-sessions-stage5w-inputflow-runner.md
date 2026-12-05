# Stage 5w — focused InputFlow runner and CI blocker

2026-12-05; branch `feature/studio-preview-sessions`; parent `bde6cc3acf471f3397153a2687c2f86ad2da2963`.

## Changes
- `tools/studio/verify_headless.sh`: add `--inputflow-only` and run the same four InputFlow tests in the full headless path. Use existing CMake test sources, C++20, Release flags, NDEBUG-safe assertions, warnings, temporary cleanup and failure propagation.
- Feature manifest and architecture documentation updated. No runtime, SDK, permission or GPU gate change.

## Verified
- GitHub workflow API reports `.github/workflows/studio-html5-web.yml` workflow ID 424382277, state `disabled_manually`. Generic CI run 47490331478 queued at initial check. No enable-workflow action is exposed by the connected GitHub tools. Did not bypass the disabled workflow.
- Actual container git ls-remote exit 128 (DNS); full checkout unavailable.
- Static review of native CMake confirmed all four test targets are registered and have no explicit engine link dependency.
- Actual reconstructed parent runner git hash-object: 39550e19284d781077252d645ce59530dedadc33. Candidate runner git hash-object: 46d923afe8f922b39ceb7dbdf2d09060296f774f.
- Actual bash -n PASS. Six isolated shell fixtures using a mocked compiler and generated dummy executables: correct four-test routing, compile failure propagation (19), test failure propagation (23), unknown mode (2), missing compiler (2), unchanged Preview mode routing. 6/6 PASS. These are runner tests, not InputFlow tests.
- Real InputFlow compilation and execution, full headless suite, complete React/Studio build, integrated CTest, skill catalog runtime, actual WebView/device/Undo/Hospital/Metal acceptance NOT RUN. No main merge.

## Remaining
A maintainer can enable the Studio workflow in GitHub Actions, then run it on this branch. Locally run `CXX=clang++ bash tools/studio/verify_headless.sh --inputflow-only`; resolve actual compile/test failures before workstation `bash tools/studio/verify_mac.sh` and the manual Stage 5s matrix. Do not mark the feature ready from runner fixtures.
