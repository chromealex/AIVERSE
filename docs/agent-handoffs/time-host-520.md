# Time and space · host delivery

Branch feature/aiv520_time_host from origin/5.2.0 at 5aa63c4ea1.
Gameplay, Q3 and Q4. The integration stage covers the four host checks in
docs/gameplay/mechanics-5.2.md. Use existing Simulation commands, ECS owners,
SpatialWorld, NavLink and current residency decisions. Host operations run
under existing exclusive world access. No new input context, scene renderer,
external packages, generated site files or root build targets.
Test each host in fixed and floating-point numeric modes. Verification pending.

## Host contracts

- CHRONOS hosts register ChronosAdmission on the recording owner, declare
  its command write, and check the authenticated player at dispatch. Submit
  chronosSpawnRequest through Simulation. Pass confirmChronosSpawn a live
  ownership predicate. Advance the application serial only after success.
  The source receipt survives a save even if the transport sequence changes.
- PALIMPSEST hosts use confirmPalimpsestRestore with the current debris claim,
  trusted template and reserved collider and bridge link. Run the existing
  support and collision checks under the same world exclusion as publication.
- PARALLAX stores free CarryableDef and CarryObjectPose instances on one
  entity. The host resolves current views, carry rights, mass policy and the
  top-surface navigation link. Rebuild spatial tickets after a load.
- FOLD hosts refreshFoldLink on residency and seam changes, use visibleFoldPoint
  for sight queries and confirmFoldBody for movement. Invalidate the revision
  on either kind of change. Supply authoritative residency at both surfaces
  and the actual arrival point. The spatial owner selects the nearest seam.

GPU-TWIN and SIMD exemptions cover only serial command validation, single-link
publication and ordered ECS effects. Existing motion, support, pathfinding
and spatial queries stay with their respective engine owners.
