# fledge-apps, stage 6: no own base64 and PNG in the editor and Studio

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-ui-kits.md, target `6.0.0`.

- Seven copies in `apps/editor/core` (`PreviewEncoding.cpp`, `MapCollab.cpp`, `ModelingImageOps.cpp`, `ModelingPackOps.cpp`) and
  `apps/studio-native` (`StudioHumanLookDocument.h`, `StudioHumanPackage.h`) are gone. All use `engine/data/Base64.h` and
  `engine/data/PngWriter.h`, whose code is `engine/fledge/digests.fdg`.
- What damaged text gives: docs/fledge/apps.md, "Differences".

Results (Linux container, GCC): the copies and the engine's functions with the same input, 200000 random texts, a third of them right,
and 300 random pictures: right base64 and PNG are equal byte for byte; no damaged text that was read before is refused now. The changed
files of `apps/editor/core` compile.

CTest `collab_studio_tests` passes (Release).

NOT RUN: Studio (needs a build of `apps/studio-native`), `nemi_tests`, WebAssembly, MSVC, macOS, iOS, Android.
