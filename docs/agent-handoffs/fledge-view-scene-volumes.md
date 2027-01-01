# fledge-view, stages 48 to 50: volumes of a scene, shared fields, programs alone

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- Stage 48 (a0d79c41e): `volume_pictures.fdg`, `volume_times.fdg`, C++ side `VolumePictures.cpp`. 960,000 pictures, every call of the device the same.
- Stage 49 (2904ca074): `volume_scene.fdg`, `shared_spans.fdg`, C++ sides `SceneVolumes.cpp`, `SharedFields.cpp`. 11,100 scenarios, no difference.
- Stage 50 (d21615916): `program_alone.fdg`, `kept_files.fdg`, `graph_library.fdg`. 16,000 scenarios, no difference; a particle in and out is
  slower (0.17 us instead of 0.01), to do before 6.0.0.

Checked here: the comparison above, own tests of the modules, syntax of the C++ that uses them. Not run at this commit: the full build and its tests, Metal, a phone.

Next: the loading screen and the skeletons as a whole (fledge-view-screens.md).
