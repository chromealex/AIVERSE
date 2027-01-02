# MORPH stage 11 follow-up for Fledge

Base `8ba40de43d` on `codex/nemi-dec29-port`. The
[game integration handoff](../agent-handoffs/fledge-clients-process-morph.md)
records the four schemas, impact enqueue policy, tests and next checks.
Use the ordinary MORPH installer only when gravity is off. Call it once
even on an empty map when the suite flag is on. The focused tests passed
5/5 fixed and 5/5 float. No native builds or COW replay were run.
The integration measurement was 31.3% switched and 55.7% written.
