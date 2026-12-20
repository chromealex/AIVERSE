# AIVERSE 5.2.0 · viewer-owned project geometry

Base 3ee970e796 on feature/aiv520_time_client. Q3 and Q4.
Project the live ECS state as NativeModule::Body data for a nonzero,
authorized viewer. Use GameCore prototypes, omit missing types and limit
the number of new bodies per call. Check another viewer, hidden sources,
control transfer, commands, clean restore and read-only access.
The integration owner supplies the shared hook, client and model assets.

## Projection contract

Use libraries/include/aiverselib/mechanics/project/TimeView.h and call
authoring::appendTimeView(host, world, viewer, bodies) on the read-only
snapshot. A nonzero, live, occupied player seat sees its own on-map sources.
The echo requires the original controller and the matching live source clip.
Zero, an unknown slot, missing prototype, destroyed or hidden source yields
no new record for that source. Per call at most 128 bodies are appended.
Each portal pair is emitted as a whole. GameView retains terrain and fog.

- echo_view uses the runner model dimensions with a distinct violet tint.
  Position and direction are read from the movement echo's transform.
- panel_view, board_view, seam_view and seam_closed_view are unit cube
  prototypes with the origin on the bottom face. Use model scale 1. The
  project owns colors, suggested mint, amber, turquoise and coral.
- The anchored panel bottom is the local box base center. A missing piece
  is invisible. The board projects local depth along +X and width along -Z
  on the stand, so both placements fit inside the Workshop map. Its near
  center on the ground is (11,0,8) and extent is (1,0.5,2). The far center
  is (15,0,8) with extent (2,1,4).
- A frame encloses each aperture with two outside posts and a top bar.
  The entry spans X at (7,0,8) and the perpendicular exit spans Z at
  (19,0,8). Both openings are 2 m wide and 3 m tall in Workshop. Closed
  frames add a crossbar. Transform values follow the project's flat grid.

GPU-TWIN and SIMD exemptions cover presentation extraction and sparse
authorization checks. The existing renderer consumes the returned records.
