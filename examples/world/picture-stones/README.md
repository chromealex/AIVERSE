# Picture stones

A stream bed of 32 x 32 metres with two repeating ground textures. `soil` shows a few pebbles in loam, `gravel` a dense
bed. Near the camera every stone that the textures show stands as a rock on its own picture
([Ground cover](../../../docs/game-format.md#stones-of-the-ground-texture)).

Run it from the repository root and go down to the ground:

```sh
AIVERSE_CONTENT=examples/world/picture-stones AIVERSE_CAM=15.5,14,1.2,28,20 AiverseGame --map 0 --spectate
```

The two `*.stones.json` lists came from the textures by MCP:

```json
{"name": "terrain_picture_stones", "arguments": {"layer": "gravel"}}
{"name": "terrain_picture_stones", "arguments": {"layer": "soil", "height": "textures/soil_height.png", "depth": 0.032}}
```

`gravel` has only a normal map, so its heights are integrated from that; `soil` has a height map. The textures were
rendered in Blender for this example (CC0).
