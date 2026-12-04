# Hospital SDK · 2026-12-04 · planning

Baseline 5e9b955c724bc6a42b1ab4415d24f23edb5ea7fc. Plan 9615da269d047da424df29401a23796eef8c3792 in docs/hospital-sdk-plan.md. See docs/agent-handoffs/medical-hospital.md for the released dependency.

Checked the plan with Python 3.12 for ordered H01–H09, D01–D09, C1–C3 and local link targets. git diff --cached --check passed. Documentation only. No Hospital implementation, runtime tests, hardware or institution access. The original Word document stays outside Git.

Next register H01, verify the public Medical SDK boundary, and implement the synthetic offline ward with replay and signal loss. Keep integration separate from the pending Medical SDK base branch.
