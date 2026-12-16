# Verification records for existing features

Tested clean main at `affc2c4b13399ef2a48d1397e686e646b932b2d8` in
`feature/aiv210_evidence`. Only the test records and their references change.
No roadmap status, policy, runtime or test expectation changes.

- `agent-feature-reach` and `agent-onboarding-discovery` share
  `docs/evidence/catalog-wizard-210.json`. All six catalog sections passed.
  The catalog check validated 339 skills and 26 intents. C++20 syntax checking
  passed on WizardAgent.cpp. No interactive editor session.
- `docs/evidence/discovery-mcp-210.json` runs the onboarding cases over
  stdio with a prebuilt native Debug server, the editor disabled and the
  checked-out tree as the engine root. Contact shadows matched by intent.
  Physical sky ranked first and returned the expected document. Reading
  an unknown skill returned a tool error. The initial local probe looked
  for an id field on an intent. The recorded probe checks the actual
  intent field and passed all four cases.
- `ci-perf-regress` has the passing fake-renderbench regression in
  `docs/evidence/pose-regress-210.json`. This checks the tool, leaving
  the walk-regression-poses dependency and physical captures separate.

Each JSON file contains the exact command, tested commit, exit status and
digest of its adjacent log. Next, rerun the native editor regressions
against a matching build and check the remaining platform evidence.
