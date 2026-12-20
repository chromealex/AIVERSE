# AIVERSE 5.2.0 · project bindings for time and space

Base 8739de38e5 on feature/aiv520_time_project. Q3 and Q4.
Install only bindings on matching live entities. Register the owners once
per simulation and test fresh-world byte restore. Exercise player rights,
bounded history, placement limits and a pair of local portal surfaces.
The shared authoring ABI, project module and editor are integration work.
Verify Fixed and Float using the shared header and a small native consumer.

## Host contract

Use engine/mechanics/TimeFields.h for the shared authoring descriptors.
During setup call authoring::installTime from
libraries/include/aiverselib/mechanics/project/TimeBindings.h after allocating
the map entities. It filters live entities by spec ID and supports batches.
Multiple mechanics can share an entity. Repeated entries keep its first owner.

- Chronos player selects one slot from 1 through 8. maxDoubles bounds concurrent
  actors per source at 1 through 8. beginProjectChronos and confirmProjectChronos
  require the seat to exist, be alive, be controlled and pass the supplied game
  permission. The map alone never starts a recording. The game host still
  admits input, supplies idle frames and authorizes playback actions. Install
  addChronosPlayback before installTime when using automatic playback so the
  existing chronos.clip registration is reused.
- Palimpsest creates one anchored local unit piece, with health, armor and a
  historyTicks snapshot window up to 3,600. Existing structural owners are
  left untouched. Record later samples when the host changes the piece.
- ParallaxPolicy binds maxDepthM, maxScalePercent and keepDensity. Use
  confirmProjectParallax with actual CarryableDef and CarryObjectPose instance
  components. The game supplies its existing free object, current link and
  spatial generation. Rebuild transient placement requests after loading.
- FoldPair stores a local pair of perpendicular Portal surfaces, sized with
  halfWidthCm and halfHeightCm. exitOffsetM places the local exit along X.
  open sets the initial gate state. Both live gates and the traveller's
  FoldBudget can be saved. Supply world placement and residency at runtime.

GPU-TWIN and SIMD exemptions cover only map decoding, ECS registration and
one-command authorization. Movement, collision, structure, replay and
transformation remain with their existing owners.
