# Native material authoring verification

Stage commit `48ee00046c663e098d5b6d19f155cdf6e8d14a30` adds the isolated MCP reproduction and records its output. The binary was built in the merged-tree Mac quick build at `/Volumes/KINGSTON/AIVERSE-builds/macro-main-dec02/all-tests/aiversemcp`. The material operations run against a temporary copy of the showcase project. Each native MCP invocation starts a fresh process.

Run `python3 tools/macro/check_material_authoring.py BINARY ENGINE SHOWCASE SCRATCH`. The run created and read a granular MACRO material, verified the persisted Turret assignment, validated and saved a macro_bark graph, reloaded its source, baked a new set, and created an inherited material referencing real normal and physical height maps. Output is in `docs/evidence/macro-native-material-authoring.json`. The native registry audit also passed with 495 registered tools, 18 required families and all eight MACRO authoring IDs present.

Next step is the integrated Studio and renderer checks and publication gate.
