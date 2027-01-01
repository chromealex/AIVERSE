# City snapshot receive cost

Code `b215456e5e` follows `6a736dcefd`, registration `2c8d208b57`. Last reported integration progress was 31.4% switched and 58.6% written.

## Native layout and scope

`engine/net/city/CityNet.cpp` uses the 14-byte EntityState layout of city.fdg. The Fledge client used to decode moving entities into an intermediate array before updating its view. `engine/fledge/city.fdg` now validates the snapshot and decodes shots in snapshot_head. The same unit decoder serves the unchanged array API for native callers and the direct path in `engine/fledge/game/city_client.fdg`. The ID, kind and two little-endian words cover exactly 14 bytes. Z combines the last byte of one word with the first byte of the next. No extra reads beyond a validated row are required.

The client checks IDs in packet order and updates known rows in place until the first miss. The normal map lookup rebinds that row before the next run. Duplicate IDs preserve the last write. Expiry and removals keep the existing cache invalidation. An early direct version with individual field reads failed to improve timings. Packing those reads and separating the allocation-free loop recovered the cost. No C++ or generated files changed here. Refresh the generated media module during integration.

## Verification

- Pinned JIT `fledge test --in city_client_test.fdg city_client_test.fdg` staged with the engine package passed 7/7 in each mode. `fledge test --in city.fdg city.fdg` passed 4/4 in each mode. Two new checks compare 3000 decoded rows to both the array interface and the previous per-field byte offsets, including changing order, duplicate IDs, truncated shots and no moving-array allocation.
- `python3 tests/tools/fledge_city_server.py "$BUILD_ROOT/perf-arm-reference" --release-bench` and the same command with `"$BUILD_ROOT/perf-arm-float-old"` passed 445/445 rows in each mode against the original native host and its pre-change codec. The native array wrapper's final guard was changed to check positive unit count, preserving the previous behavior for negative tick arguments. The two module suites were repeated after that edit. This guard is outside the client timing path.
- Seven samples each include 2048 loopback packets of 250 moving units in stable order. Median microseconds per snapshot in deterministic mode were C++ 1.49, Fledge JIT 2.28, Fledge Release 1.39. In float mode C++ 1.46, JIT 2.32, Release 1.40. Release previously measured 1.87 in both modes. The new Release ranges were 1.36–1.40 and 1.34–1.48. These measurements cover the specific receive loop, not a whole match or a heavily reordered stream.

Next check application wiring and vehicle and incident scenarios. This stage does not change the separate continuous-input float trigonometry discrepancy.
