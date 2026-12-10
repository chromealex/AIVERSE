## Squash-aware evidence provenance and manifest backfill • 2026-12-05

Branch feature/agent-tooling-dec05. Code commit 462ab26cf, merged with origin/main b5e75e426 as d298efd79.

- tools/agents/evidence.py
- tools/agents/check_feature.py
- tests/feature_gate_test.py
- docs/agents/feature-contract.md
- docs/evidence/{feature-gate-squash-provenance,feature-gate-contracts,feature-gate-skill-catalog,mac-build-test-runner-linux,warcraft3-world-python}-d298efd79.{json,log.txt}
- docs/features/{feature-gate,mac-build-test-runner,particle-display-blending}.json
- docs/features/{lens-openxr,lens-shoulder,physis-fire-detail,spectrafx-evolution-parity,studio-forest-stream,studio-windows-drop,studio-windows-gl,traversal-presentation,warcraft3-world,studio-project-catalog,studio-console-build-log}.json

T-1. `--ready` rejected every squashed feature: the tested SHA had to be an ancestor of HEAD, and any later commit anywhere in main made the evidence stale. The strict check now links the tested commit by ancestry, a fetched `refs/remotes/origin/*` branch, or a commit message in HEAD's history that names it with at least 9 hex digits. The commit object must exist locally. A SHA quoted only in a handoff or manifest does not link it. The tested commit and HEAD must then match on the manifest's `changed_paths` plus repository files named in the test command. Without a scope, for example capability coverage, the whole tree is compared. Handoff folders and the roadmap and feature-policy registries count as records. A stale message names the main commit where the tested code landed and how many later commits changed it, or says that no main commit had that content. Git stderr no longer leaks into the gate output. The rule is documented in feature-contract.md. GateTest has a squash fixture covering ancestor, published, local-only, recorded, too-short, fabricated, unlinked and stale cases.

Integrator review: this is a trusted gate-policy change. Two parts relax the old rule: (1) freshness is scoped to the feature's declared paths instead of the whole tree; (2) docs/handoff(s)/, docs/devlog/systems.json and docs/agents/feature-policy.json are now treated as records.

T-2. The 9 skeleton manifests now carry specific notes from their handoffs. PASS is used only where a file shows it: handoff (all), documentation where a docs page was updated, and skill where the changed SKILL.md describes the feature and the catalog check passed. Device results described only in handoffs (Mac camera_behavior, Adreno and M3 SpectraFX parity, MinGW compile-only) stay not_run and are cited, because no recorded report exists. warcraft3-world gained a recorded Python run (30 tests). Its C++ tests are still not run. studio-project-catalog and studio-console-build-log had their remaining "Pending" checks replaced with what is and is not verified. Only the project-catalog skill changed to pass.

T-3. feature-gate now points to the logs its e0b95cf24 reports actually name (feature-gate-a4a078735-*.log.txt; digests match). mac-build-test-runner: tested commit 94c1262b5 is not on origin (GitHub refuses it) and not local. Its report is kept as history and replaced by a Linux rerun of tests/test_unified_runner.py (12/12). particle-display-blending: the STRATA instanced reports name 4dc44fc67, 3cd30c523 and 907104393, which are unavailable. test_reports now lists the reports it already cited whose commits exist. arbor-bark-specimens: tools/renderbench/bark_specimens.py exists in current main; no change needed.

Tests run here (Linux, Python only; no C++ builds): GateTest 14/14, check_contracts 0 errors, skills catalog 310 OK, test_unified_runner 12/12, warcraft3 importer 30/30, all recorded on d298efd79. Two McpAuditTest cases in tests/feature_gate_test.py fail on origin/main b5e75e426 as well. They are not caused by this branch.

Remaining: unknown-SHA reports still referenced by rt-reflections, rt-dynamic-geometry, rt-materials-gbuffer (strata-instanced-*), studio-project-catalog (studio-cutover-*) and windows-msvc-portability. Most strict errors on main are now genuine staleness: code in the feature's own declared paths changed after its test. Clearing them needs reruns on the Mac queue, not a gate change.
