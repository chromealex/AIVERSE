# Registration of shared systems

Implementation cfc3815673.

Compared `engine/sim/SystemRegistration.h` at `8e38b005c3` on
`codex/nemi-dec29-port` against the Fledge match owners.

- `game/system_registration` borrows callbacks from one host. The owner
  stays outside snapshots. A missing command predicate now differs from
  a predicate that never claims a command. `game/outside` returns false
  in both cases. Only the latter registration may join a grid, as in
  `GameCore.cpp`. Fledge checks at registration time in the setup callback.
  Project installers adding systems without a nested host still work.
- `SharedMatch.cpp::sharedAccess` covers weapons, scripts for damage
  hooks, bridge and grid data, then the host character declaration.
  `game/match_setup` applies that order to bodies, characters and damage
  without changing execution order. `game/match_run` extends the core
  outcome declaration with the host's reads.
- `game/actor_run` implements `ActorGridBodies.cpp::declareCharacters`
  and the result read of State. The actor system combines the dependencies
  of the character and projectile stages of `ActorModule.cpp`. Its
  standalone instance omits the optional GridHits write.
- The other callbacks for commands, characters, result, saves and hash
  remain in the existing owners. Top-level modules use direct setup,
  match gates, archive owners and snapshots. Keep the header outside
  Ready. The C++ typed service lookup still serves the editor's
  `FieldEditHost` gateway. An explicit service must reach the editor when
  that client moves. The generic top-level factory also has optional
  environment and archived-state hooks beyond the shared actor case.

The first two cases reproduced a missing shared declaration and failure
to reject a host without ownership. The final `Registration access`
interpreter filter passed 3/3 fixed and 3/3 float. No native build, editor
test or full gate here.
Additional fixed filters passed 3/3 shared registration, 3/3 Sim headers,
1/1 shared actor and grid dispatch and 1/1 shared snapshot first writer.
