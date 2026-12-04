# Studio Scene · cast shadows

Source 4552a04ca8df7a03a24c56e7a36630d8cccc761c on feature/studio-plugin-dependencies. In apps/studio-native/StudioScene.cpp the map uses Renderer3D::defaultQualityFor with the desktop device. Material, VFX, building and planet previews remain separate. Leaving the adaptive facial preview restores the standard High map size. No shader, authored lighting, file format or AO changes.

Built aiverse_studio on macOS arm64 Metal. Open the Foundation sample in Studio, load maps/floor.json and capture Scene via view_screenshot at x 27.52, y 0.49, z 35.08, distance 3.48, pitch 38, yaw -12, 1280 × 800. Use the previous build or AIVERSE_SHADOWS=off for the control. Compare the floor across the tip of the leaf shadow using Pillow.

    python3 tests/studio_scene_shadows.py before.png after.png 510 414 76

Observed luma difference 0.0 in the lit control, 77.3 in shade and 15 intermediate samples in the final build (14 in the initial probe). See the [paired captures](https://github.com/chromealex/AIVERSE-SDK-Hospital/tree/feature/foundation/docs/screenshots/h01/soft). Check additional GPUs and viewport frame cost before integration. Merged-tree Mac quick pending.
