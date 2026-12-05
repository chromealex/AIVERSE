# Studio Scene · rigid transparency

Branch feature/studio-plugin-dependencies, source 2e8cab7c5ead3edbc3821b9732babfe5edf5ec40.

In apps/studio-native/StudioScene.cpp the document loader now lets Renderer3D process blended primitives in rigid models. Mesh limits, deformation and skinning restrictions, asset checks and fallback for invalid files remain. Picking uses triangles, including glass. No project schema or bridge changes.

macOS arm64, Metal, Debug. Built aiverse_studio. Generated a fixture with
`python3 tests/studio_rigid_transparency.py "$OUT/fixture"`. Open Test.aiverse and maps/test.json. Use view_screenshot on scene with x 8, y 1.5, z 8, distance 7, pitch 10, yaw 0, width 960, height 600. Check the resulting PNG with the same script and Pillow.

The original host showed a blue box and all three probes sampled sky (185, 200, 214). On the new host the controls were (202, 26, 29) and (24, 201, 30). The middle pane over the red backing measured (162, 160, 29). The image test passed. Transparent layers remain subject to the renderer's object sorting. Windows, Linux, web, performance and merged-tree Mac quick are pending. Check mixed-material assets on those backends before integration.
