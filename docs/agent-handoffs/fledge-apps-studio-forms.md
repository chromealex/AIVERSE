# Fledge, apps: values of Studio's pages, World Processes of maps, the inspector, marks over the scene

- `apps/editor/fledge/studio_forms.fdg` checks what a page sends for light, materials, MACRO, rigs and looks. The headers of
  `apps/studio-native` keep the files and the names that others call. `StudioProjectFolder.h` is the one way to a folder of a project.
- `apps/editor/fledge/studio_telemetry.fdg` is the window of reports from devices; `StudioTelemetry.cpp` keeps the socket and threads.
- `engine/fledge/process_forms.fdg` has one table of the 33 components of World Processes. The headers of `libraries/include/nemilib/world`
  ask it through `engine/world/fledge/ProcessForms.h` and make the components of the ECS.
- `apps/editor/fledge/studio_inspector.fdg` makes the inspector from facts: `StudioSession::entityFacts` says what the engine knows. When a
  mesh is set, the step may ask about a file, a GUID or a material and is called again with the answer (`StudioSession::meshAnswer`).
- `scene_marks.fdg` draws, `process_drag.fdg` has the handles, the drag and the request of its release. `StudioHost` finds what is under
  the mouse and keeps the drag as one `Json`. Marks of the map are made again only when the document or the layer changes.
- About 40 tests of Studio that need nothing of a Mac now build on Linux too: `-DNEMI_BUILD_STUDIO_HTML5=ON` with `libwebkit2gtk-4.1-dev`
  and `libsqlite3-dev`.
- Trap: `sed -i` over `apps/editor/fledge/*.fdg` turns the links to `engine/fledge` into files.

- Fixed on the way: `referenceTarget` answers with a `std::string`; two places of `StudioSession.cpp` kept only a view of it. Objects
  without a World Process at the end of a link belong to the marks of a map (`StudioSceneMarks.h`). Both fixes are in the next stage's commits.

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test`: forms, telemetry, inspector, marks, drags | 51 passed |
| Old C++ against Fledge: values of pages | 3,432,269 comparisons, 0 differ |
| `process_forms`: 272,730 components | the same digest |
| `StudioInspectorTests` with the old and the new `StudioSession.cpp` | 6,642 answers; 4 differ in the order of keys of one property |
| Marks, handles and drags | 42,454 cases; 62 differ by a centimetre or less (rounding), as listed in `docs/fledge/apps.md` |
| CTest, whole build, other compilers, macOS, web | not run |

