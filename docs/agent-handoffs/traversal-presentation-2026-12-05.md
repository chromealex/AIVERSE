## Snapshot pose round trip • 2026-12-05

Branch feature/traversal-presentation-dec05 from origin/main f723e550b. Stage commit 38e0cadfdf11255baca800ebd61a9279e01c113a.

- tests/fps/tests.cpp: `traversalSnapshots()` (called from `network()` on the 200-character snapshot).
  Full packet: two poses add exactly 4 bytes after the unchanged plain packet; decode restores them; a plain
  packet decodes with no poses. Refused: a pose for the receiver's own slot, for a dead or absent character,
  slots out of order, a None pose. Delta: `snapshotRecords` makes one record per posed slot, `recordsSnapshot`
  restores the poses, a record moved to the receiver's slot is refused, an erased record ends the pose.
- docs/features/traversal-presentation.json: path and persistence note.

Evidence: syntax-only compile of tests/fps/tests.cpp here (only the unrelated AIVERSE_TEMPLATES_DIR define is
missing outside CMake). Not built or run yet. Mac job 61-roadmap-features-traversal queued: aiverse_fps_tests +
aiverse_camera_behavior_tests, ctest `^(fps|camera_behavior)$` (camera_behavior holds the TraversalPresentation
envelope checks).

Next: on green record an evidence report; then captures of both moves with the hand-off to ordinary locomotion
(Mac client), skill text in aiverse-character-locomotion.

### Mac result • 2026-12-05

Mac job 61-roadmap-features-traversal on 75e25f8ffecfc262855ff410d322cee4c7fb7bac (Release, AppleClang), RESULT 0:
ctest camera_behavior passed (0.57 s), fps passed (6.27 s), 2/2. Sanitized log:
docs/evidence/traversal-presentation-mac-75e25f8ff.log.txt.
Next: captures of wall run and grapple with the hand-off to ordinary locomotion (Mac client); skill text.
