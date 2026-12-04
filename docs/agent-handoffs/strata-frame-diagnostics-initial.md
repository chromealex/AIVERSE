# STRATA frame diagnostic, 2026-12-04

Branch codex/strata-web-qa-dec04, base 66e9ad6f9dc3b1d0e0ecaed70f49da24e1930838.
On Galaxy A05s Chrome the first 300-frame window reported 0.00 ms and
60000000 fps because both timestamps were taken on frame 300. Subsequent
legacy intervals were 574.30, 585.95 and 584.38 ms. The native acceptance
script fixes the camera rather than flying. Reproduce this baseline and
a separate flight. Keep the existing renderer and default policy intact.
Next isolate diagnostics per view, start sampling at the first frame, reset
on successful scene replacement, and test independent windows and reload.
Paths are listed in docs/features/strata-frame-diagnostics.json.
