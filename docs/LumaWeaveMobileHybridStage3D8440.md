# Stage 3D.8.4.40

Commit 558f307eab7458ae08d782dc99d1c07392c3c523 adds surface refinement pipeline creation and checked two-pass trace/refine dispatch. Shared lookup budget covers rays*levels*(trace steps+refinement iterations+8), refinement capped at 64. Reuses hit buffer and seven storage bindings. Host order callback must encode actual storage visibility, host owns pipeline/snapshot lifetime and fences. Native lighting consumers and actual barriers pending. No builds/tests or main merge.
