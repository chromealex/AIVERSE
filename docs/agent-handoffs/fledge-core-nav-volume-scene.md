# Air and water routes and baked static scenes

Base ad5e3064e2. Plan b653715509. Implementation and regression tests
751fef4620. Last shared measurement before integration was 31.4% switched
and 59.2% written.

## Scope

* `engine/fledge/game/volume_navigation.fdg` adapts GridLinks to
  `air_ways.fdg` and the navigation/volume package. Use air.air to inflate
  obstacles and air.is_clear to test lines. Use volume_space for repeated
  searches over the same occupancy and switches. The prepared space uses
  the package representation directly, with x and z exchanged. Rebuild
  after changes. find_path takes the native limits explicitly (normally
  200000, smooth true, no links), clamps the unsigned budget at INT32_MAX
  and reports partial paths, expanded count, full cell sequence, points
  and one-based incoming links. Without links that last list is empty.
  The existing volume_paths.fdg kernel remains the GPU twin.
* `engine/fledge/game/static_mesh_scene.fdg` reads game_data.Node with
  data_fields, preserving decimal parsing in the selected numeric mode.
  Only a single untransformed static mesh is accepted. Its validated
  triangles go to game/ground_mesh.fdg. Level-load decoding is CPU only.

## Comparison

Compiled the original tests/libraries/nav_volume.cpp and
tests/render/splat_proxy_scene.cpp using Clang C++20 with -O2,
-ffp-contract=off, NEMI_NUMERIC_FLOAT=0 then 1, Fixed and FixedMath and
the corresponding prebuilt nemi_fledge library. Each nav_volume run matched
Dijkstra on 232 reachable routes with 108 link steps. For the scene test
the initial link with only Json.cpp missed buildSplatProxy and
splatProxyMesh. Adding the existing SplatView.cpp resolved both. Proxy
scene export and NAV routes passed for both modes. The optional Box3D
branch of that test was not enabled.

A temporary C++20 probe called the original VolumeNavigation.h,
StaticMeshScene.h and NavGround.h for the fixtures in
`tests/fledge/modules/nav_volume_scene_test.fdg`. The volume probe mixed
the occupancy bytes and, for every path, expanded count, partial flag,
three lengths, every Q16 point component, raw cells and incoming links.
A missing path mixed 99. Starting at 7, each word was XORed in and the
result multiplied by 16777619 modulo 2^32. Across the 240 queries the
cumulative hashes without links, with an empty set, with both authored
links, after disabling the first and then enabling the second were
4206220495, 1195523943, 216252361, 1217386033 and 929166741 in both modes.
The baked scene at height 0.1 produced one rectangle and digest
3232058507405822754 fixed or 10799081082473677915 float. Decimal,
negative, null, oversized, exponential and overflowing indices produced
the original errors.

Fledge 7e23e18aa9 interpreter filter `nav volume scene` passed 4/4 in
each mode, including size checks at and beyond both native limits.
The two air_ways_test.fdg golden tests for Fix and Float also passed.
Next run the merged suite before switching any native callers. No
full build, kernel dispatch or header removal was performed.
