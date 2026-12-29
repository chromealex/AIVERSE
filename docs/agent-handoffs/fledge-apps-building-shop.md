# Buildings on request, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/building_shop.fdg`: styles by name, `make` and `get` (a building that was made is kept), one building at many places (`kind`, `put`,
  `seen`), pictures of walls. `Shelf[T]` is the store of all of them: the longest unused goes first.
- `engine/fledge/building_walk.fdg`: someone on the way through rooms, stairs and lifts.
- No new functions for C++. The old files stay until their callers are Fledge, see `docs/fledge/apps.md`, "Ready, waits for its callers".
- One thing differs on purpose. The name under which the C++ keeps a building leaves out the detail, the wanted number of triangles, the depth of the
  footing and the kinds of stairs, shafts and landings: two requests that differ only there got the same building. Here they are part of the name, so
  names of models differ from those of the C++. The C++ still has the fault.
- `weight` (bytes of a building in the store) is an estimate of its own, near that of the C++, not equal.
- Checked beside the old C++ in one program with the same random calls, fixed point only: 36,000 requests and placements (7,783 buildings made, 9 styles),
  1,500 rounds each of the store and of the pictures, 1.2 million steps of 3,000 walks (2,128 rides): 37.5 million numbers, 0 differ. Requests to
  the store kept to fields that the old name knows.
- Not run: `nemi_tests`, float mode, speed, a real frame.
- Still C++ only: `BuildingLiftController` as a component of the ECS (`BuildingCirculationRuntime.h`); its rules are `building_lift.fdg`.
- Next: input and window of MARKUP in `apps/client`.
