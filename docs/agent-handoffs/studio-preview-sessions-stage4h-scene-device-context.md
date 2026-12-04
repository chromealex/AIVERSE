# Stage 4h — main Scene touch and gamepad context

Implementation 686588dca7ba28c8ef3fe7aa4fb2d445f33838c0; branch feature/studio-preview-sessions.

Shared physical pad normalization and canonical action declarations extracted into StudioNavigationDeviceInput.h. Preview keeps the same mapping IDs. Main Scene uses a persistent SceneDevices InputFlow context and platform InputFlowAdapter for touch, with separate state from snapshot-based mouse/keyboard. Device profile maps pad controls to SceneDevices. Touch is navigation-only, globe orbit is preserved, gamepad uses neutral acquisition and one-shot focus. Composite-only cameraDevice bridge reuses physical parsing; authored capture suppresses device navigation. Project loading cancels state. Added C++ regression source.

Native build/tests NOT RUN. Next wire composite adapter, native pad polling ownership and platform focus. Native touchscreen handling and actual hardware/GPU acceptance still pending. No main merge or release.
