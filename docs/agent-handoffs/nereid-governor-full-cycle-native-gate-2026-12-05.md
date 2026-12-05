# NEREID full-cycle native gate — 2026-12-05

Tested candidate 667fa63f62cc7602746df55d9854f7eb9e093b00, branch codex/nereid-governor-full-cycle-dec05.

Executed evidence: [standalone CI 47484989622](https://github.com/chromealex/AIVERSE/actions/runs/47484989622) completed/success; job 145564462887 log verified. C++20 with warnings-as-errors and UBSan: PASS NEREID water governor: frame budget, hysteresis, ordered samples, transition, ripple fade, reflection fade, dual admission, near guard. Python self-test: PASS governor transition and live-evidence audit (synthetic rows only), including missing/mislabelled full-cycle capture rejection.

Original branch native [run 47484590215](https://github.com/chromealex/AIVERSE/actions/runs/47484590215), source 22252306c6902de4f0a96597a04dedca9529afdb, still in progress at inspection. Enabled existing native GLES workflow for the candidate branch so its 36-image gate and real adaptive measurement check can run independently without canceling the original job (concurrency group keyed by ref). No runtime, test threshold or renderbench source changed here.

Remaining: actual HDR replay equality, complete capture cycle, real host evidence, Metal dual-target (both directions), physical GPU profiling and merged-tree Mac quick gate. Candidate native gate not yet completed; no promotion or merge to main.

Changed: .github/workflows/nereid-gles-capture.yml, docs/features/nereid-ocean-acceptance.json, docs/agent-handoffs/nereid-governor-full-cycle-native-gate-2026-12-05.md.
