# W1 · 2026-12-03 · parked component catch-up
Base de66735f35b5f923481a53b4b987128b7216b676 on codex/roadmap-completion-dec03.
Use the existing controller, codec and guarded region queue. Add a typed persisted clock with bounded elapsed time, exercise both a headless module and GameCore with a passenger and vehicle. No implicit physics or movement. Compare uninterrupted and restored ticks, rejection, retry, duplicate and reversed ordering, overflow and COW rollback. Tests not yet run.
