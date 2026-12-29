# Editing planets in Studio, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-scene-list.md`.

- `apps/editor/fledge/planet_view.fdg`: a planet of a map as Studio shows it: its ground, a box and a place for the model of each thing, links between
  things, places for baked light, what is under the pointer.
- `planet_marks.fdg`: outlines of areas and arrows of gravity over it, the handles of both, what a drag makes of them, and the requests.
- `authored_place.fdg`: where an object with a Transform of its own stands, with its limits. `zone_reader.fdg`: what the readers of the game say of the
  part "physis" of a map.
- `engine/fledge/climate_files.fdg`: `zones` gives the zones one by one; `fields` is made of it and answers as before. `zone_edits.fdg`: `check` and `find`
  can be called from Fledge.
- No new functions for C++: the old headers stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the new modules, `zone_edits` and `climate_files` | passed |
| Random planets of 1 to 6 cells a side beside the old headers, a third of them with damaged values: mesh, colours, things, links, light, rays, outlines, arrows, handles, drags, requests | numbers of fixed point: 15,000 rounds, of floating point: 5,000, 0 differ |
| CTest, a real Studio, speed, large planets, other compilers, Windows, macOS, web | not run |

- In floating point some zeros have another sign than before; the check takes them as equal, and a request never says "-0".
- `pick` gets the hits of models from its caller (`Drawn`): the test of a ray against a model stays with the renderer (`ModelSurfacePicking.h`). In the
  check a fixed distance stood for a model.
- Trap of the compiler: `vec4(...)`, `mat4(...)` and functions that return them do not work inside of functions with a type parameter; lists of
  numbers are used there.

Next: the overview of a planet with its caves (`StudioPlanetGlobe.h`), files of the forest's textures, the page of preview packages.
