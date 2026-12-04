# NEREID native GLES acceptance runner — 2026-12-04

Base 1c991fb592aba84ae14f6843c765f49694c49990, same branch.

The preceding commits implement transfer, recovery, integration tests and opt-in timing but lacked a repository-native build result. Added focused GitHub Actions workflow on this development branch and a reproducible Linux script. The workflow explicitly uses Mesa software rendering, never physical GPU acceptance. The script runs repository Python self-tests, configures Release/Ninja, builds and executes the real RHI regression, CPU renderer contract and LENS/PRISMA native gate independently, compiles renderbench, checks the skill catalog, preserves exact checkout and stage logs, and propagates failures. No-tests is an error. It does not claim FPS or modify automatic approvals.

Actual local checks: git ls-remote failed DNS (github.com); EGL/GLES development headers absent. Copied capture_timing_metrics, capture_profile_pair and CPU section helper from current source into an isolated Python harness: 14 synthetic assertions passed (positive saving, missing/zero/negative/bool/NaN/Inf timing, five identity mismatches, unsupported timer, unequal sample counts). This is not execution of the full repository script. The GitHub connector reported zero push/PR workflow runs for the base SHA. New workflow execution must be verified against its actual commit; source creation is not a successful CI result.

Run on Linux from repository root:
```sh
EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 bash tools/nereid/validate-gles-capture.sh
```
For a hardware EGL host remove LIBGL_ALWAYS_SOFTWARE and use the exact same executable/driver for paired measurements. After successful native validation, run the strict capture-transfer-profile gate (five paired runs) as documented in the previous handoff. Keep device allowlist empty until physical evidence and Mac gate. No main merge.

Changed paths: .github/workflows/nereid-gles-capture.yml, tools/nereid/validate-gles-capture.sh, this handoff.
