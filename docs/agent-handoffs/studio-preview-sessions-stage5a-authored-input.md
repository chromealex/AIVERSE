# Stage 5a — authored Scene primary InputFlow

Implementation b0fe09e133bb53cbbee95255f646fdcaa06ece3e; branch feature/studio-preview-sessions.

Added persistent SceneEdit action context for physical primary start, held update, release, edit admission, drag slop and selection/snap modifiers. StudioHost retains existing native hit tests and transactional brush/spline/gizmo/world-process/picker behavior. Normal click requires native gesture resolution. Cancel clears transient edit state, not commit; project/visibility and Windows/GTK capture loss cancel. Spectra dock cannot author the map. Introduced scenePointer physical bridge. Composite still uses prior handlers until next stage. Added studio_scene_edit_input regression source.

Native compile and tests NOT RUN. Next migrate composite to scenePointer, harden queue and macOS capture cancellation; verify native tool transaction/Undo behavior and input ownership. No main merge or release.
