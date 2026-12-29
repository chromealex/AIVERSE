# Fledge, apps: stage 58, the check of a map

- `apps/editor/fledge/map_check.fdg`: unknown types, repeated ids, owners, places off the map or on cells that an object cannot stand on,
  players without a start or with an unknown faction, buildings that stand in each other. C++ side: `apps/editor/fledge/MapCheck.{h,cpp}`,
  called by `MapDoc::validate`, which keeps slopes, visual detail and the trial load.
- Buildings are compared only with those in the strips of the map next to them, and the type of an object is looked up once for each type.

Compared outside of the tree with the C++ from before: 6000 random maps and 153 larger ones, 174637 findings: the same, in the same order. Times
before and now: 4 objects 0.5 and 1.9 us, 40 objects 7.9 and 9.0 us, 400 objects 513 and 100 us, 3000 objects 33.4 and 1.2 ms. Small maps cost
about 1 us more; the trial load that follows takes much longer than that.

`MapDoc.cpp` passes a syntax check. Not run: the full build, CTest, Studio, Windows, macOS.

Next: mirrored objects and the texts of a map in `MapDoc.cpp`.
