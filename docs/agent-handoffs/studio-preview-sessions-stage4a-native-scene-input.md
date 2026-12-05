# Stage 4a — main Scene native navigation

Implementation d84fbfcdb94178d4e59140673c68b47aad48c7a9; branch feature/studio-preview-sessions.

Added StudioSceneNavigationInput using canonical InputFlow to resolve physical mouse, wheel and keyboard snapshots under map/hand/globe contexts. Existing native camera math and authored tool priorities are retained. Windows host callbacks and macOS native Scene callbacks now call the resolver for navigation. Native key steps retain OS repeat behavior. Selection, transforms, brush, world-process and other authored tool paths are not migrated here. HTML5 composite still requires migration.

Verification: source reviewed; native C++ and GPU tests NOT RUN. Added studio_scene_navigation_input regression target. Next route HTML5 camera physical snapshots through the same resolver and preserve fly speed/auto-iso behavior. No main merge or release.
