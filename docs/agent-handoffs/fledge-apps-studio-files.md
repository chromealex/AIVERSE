# Files of Studio, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-planets.md`.

- `apps/editor/fledge/studio_files.fdg`: small documents in a folder of the project (rigs of faces, looks), files that a page may load, pictures and textures
  by a name in the project, icons of overlays in their colours, maps that a preview reads.
- `character_files.fdg`: looks of people with their pictures, packages that take a person to another project, the files of a finished character.
- `scene_boxes.fdg`: the box and the colour of each object of a flat map or of a scene, and what a name of the page means.
- `pulse_map.fdg`: the map below a report of PULSE. `markup_scope.fdg`: what an offer of MARKUP is bound to. `preview_page.fdg`: the page of a package with
  previews.
- `studio_layers.fdg` keeps the settings now too. `scene_objects.fdg`: a number in a map that is too large (1e999) no longer stops the program, the object has
  no place.
- No new functions for C++: the old headers stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the new modules, `studio_layers` and `scene_objects` | passed |
| Random projects on the disk (damaged files, links, wrong names) beside the old headers: answers, faults and all files afterwards; random maps, scenes, reports and settings | fixed point 4,400 rounds, floating point 2,400, 0 differ |
| CTest, a real Studio, Windows, macOS, web, speed | not run |

- The rules of a look and of a face came from a stand-in on both sides: they belong to the people of `docs/fledge/world.md`. The same holds for reading pictures.
- A file beside the old one is made after a look whether it is there, not in one step as with `O_EXCL`; two Studios that save the same rig at the same moment
  could meet there.
- The names of bark and leaves of a preset (`TerraWeaveTreePresets.h`) come from the caller: that table is not Fledge yet.
- Assembling a character (`StudioHumanCharacterBuild.h`) needs models of the renderer; only its files are here.

Next: starting a game from Studio, the overview of a planet with its caves (`StudioPlanetGlobe.h`), borders of regions, migration of a project.
