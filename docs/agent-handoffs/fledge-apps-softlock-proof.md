# Complete softlock authoring requests

Base 6d8ca86741. Registration 4e61cb9a53. Implementation 10c5e6a083.
Shared reading 31.4% switched, 59.3% written.

## Scope

Compared engine/playtest/SoftlockCheck.cpp and SoftlockCheck.h with the
existing engine/fledge/softlock.fdg proof and game/headless_softlock.fdg.
The typed request now has the native option defaults and returns a full
invalid result for bad dimensions, absent steps, bad options or model
errors. Dimension checks are shared with exports/apps.fdg. Direct typed
inputs with mismatched variable and stock flag counts are rejected before
search. The native model always supplies the two together.

The standalone host uses typed steps with reusable row storage, keeps
variable names in softlock_map.fdg and passes the proof error through to
the authoring report. CLI errors still propagate as before. No extra model
serialization on that path. The native export keeps its existing signature,
packed step layout, success row and error slot.

## Evidence

- Linked the original SoftlockCheck.cpp and tests/softlock_check_test.cpp
  with the existing Fledge archive. All hand-written checks passed. For
  seeds 1 through 20000 both reduction settings agreed with the independent
  cell-by-cell search. Safe 11908, stuck 1425, no goal 6667. The search
  explored 88503 states with reduction and 100663 without it.
- Linked tests/fledge/compare/old_sums/softlock_proof.cpp in both numeric
  modes with that same adapter and archive. For each reduction setting
  256 two-start cases yielded 48 safe, 64 stuck, 80 no goal and 64 budget
  verdicts. Including an eight-key reduction case, the full public results
  hashed to 6587497563307087012 without reduction and 166877711983564180
  with it. Both modes also checked the error and all empty invalid fields.
  The C++ adapter already calls the shared proof. The independent search
  above checks verdicts, while this comparison checks the API conversion,
  state counts, solution and findings including ordered moves and lists.
- Pinned interpreter 7e23e18aa9 passed softlock_proof_test.fdg 2/2 in
  each mode, matching both native digests. The combined softlock filter
  passed 5/5 and the headless vault filter 2/2 in each mode, with one
  overlapping test, including the 65-neighbour boundary, native report
  hashes, PNG and repeated queries on the same live match. Both modes
  checked exports/apps.fdg. No failing checks in this stage.

## Next

Both files are Ready for their callers to move. Keep the native declarations
and adapter until the C++ map, editor, demos and test callers migrate.
No generated files were touched. Rebuild the shared exports during
integration and rerun native map and demo checks against that build.
