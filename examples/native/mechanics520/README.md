# Mechanics Workshop · 5.2 development

This native AIVERSE project loads eleven opt-in mechanics from one map. Use the workshop to edit component properties, run the map and verify simulation persistence. The interactive examples live in [the lab](../../../demos/mechanics520/).

## Run the project

From the engine checkout with the build volume configured, select the native module when configuring the host.

```sh
build="$BUILD_VOLUME/AIVERSE-builds/workshop"
cmake -S . -B "$build" -DAIVERSE_NATIVE_DIR="$PWD/examples/native/mechanics520/native" -DAIVERSE_BUILD_TESTS=ON
cmake --build "$build" --target aiverse_headless aiversemcp aiverse_mechanics520_project_tests
"$build/aiverse_headless" --project examples/native/mechanics520 --max-seconds 8 --seed 41 --record "$build/workshop.rpl"
"$build/aiverse_headless" --project examples/native/mechanics520 --replay "$build/workshop.rpl"
python3 tools/mcp/test_mechanics_stdio.py "$build/aiversemcp" "$build/aiverse_mechanics520_project_tests"
```

## Edit a copy

Open the project in Studio. In the Inspector, select the first stand (entity index 2) and change the POLARIS maximum force from 75 to 123 N. Save the map and start a fresh match. The Inspector and the MCP workspace share the typed component definitions.

For MCP, call `mechanic_list` to discover fields, integer bounds and defaults. Read `mechanic_get` with `{"entityId":"entity:2","componentId":"Polaris"}`. Pass those IDs and the returned `map` and `revision` to `mechanic_set` with `"patch":{"maxForceN":123}`. Refresh after a conflicting edit. Use `"remove":true` alone to delete the component. Call `map_save` to persist edits. The stdio test uses temporary project copies.

For a live WebView test, also build `aiverse_studio` and set `STUDIO_BIN` to the Studio executable. Run the following in a graphical session.

```sh
python3 tests/studio_plugins/project_compatibility.py --studio "$STUDIO_BIN" --mcp "$build/aiversemcp" --mechanics-workshop "$build/aiverse_mechanics520_project_tests"
```

This checks all eleven Inspector cards on a copy. MCP changes the force to 110 N. The Inspector changes it to 123 N. The GameCore consumer reads the saved map and exercises NEXUS on both sides of a snapshot. A 20-point environmental hit costs the first runner 15 HP and its partner 5 HP. After loading, the same event is rejected. A new hit from the other direction costs both runners 10 HP each.

## Integrate with gameplay

Register the installer as in `native/CMakeLists.txt`, enable `project_mechanics` in the project rules and add component objects to map entities. Omitted fields use the schema defaults. The installer binds placed entities before play. For NEXUS, place exactly two partners on the same channel.

The host still supplies authorized actions and motion. For example, route an original hit through `deliverProjectNexus` and apply each resulting hit once through the damage owner. Do not feed shared damage back into NEXUS. Recording a CHRONOS double requires an authorized command. Keep physical input in InputFlow. Loading a map sets initial configuration. Restoring a running match uses the simulation snapshot and the same registered module. The workshop checks state and timers, without saving external controller or device state.
