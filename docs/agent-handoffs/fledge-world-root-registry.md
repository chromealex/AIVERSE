# Root support after planetary and planar edits

Base `595c9c81b0`, plan `b152788f64`, implementation `93ec2ab23c`. The last shared progress measurement was 31.4% removed and 59.8% with Ready included. The next measurement belongs to integration.

`game/root_registry.fdg` covers the CPU policy in `engine/world/TerraWeaveRootEvents.h`. It keeps species/key order and the original limits of one million anchors and 65,536 corrections. Restoration, network corrections and selected support changes validate before publication. Re-registration preserves the fall latch. Explicit replanting clears support. Grass clumps require opt-in and never generate tree falls. The existing soil sampler supplies planar measurements and the stable fallback direction. Unknown ground retains the existing `soil.NOWHERE` convention. A selection callback returns none to skip a plant. Invalid support on a selected plant rejects the whole update.

The planet owner stages roots separately so that pending fall receipts can fail without half-publishing the land. It now shares validation, support transitions and fall directions with the registry. The last measured anchor height is transient. The old archive omits this field, so loading a fresh record on nonzero terrain and measuring again reports a change even when no new tree falls. The regression in `process_roots_test.fdg` exercises this through actual planetary reconciliation. No archive format change.

## Native comparison

Compiled `tests/fledge/compare/old_sums/root_registry.cpp` with C++20, -O2 and NEMI_NUMERIC_FLOAT set to 0 and 1, using the existing matching Release world, engine and Fledge archives. The first probe used the wrong Archive input type and was fixed to read the byte string. Apple linker alignment warnings did not prevent either run. The two native probes and both modes of `tests/fledge/modules/root_registry_test.fdg` agreed on the following archived changes and events.

| Case | Changes | Falls | Bytes | FNV64 |
|---|---:|---:|---:|---:|
| Initial uneven ground | 500 | 74 | 26810 | 9306163857155536111 |
| Dirty half-open interval | 5 | 4 | 480 | 17761099434872812823 |
| Reload at height 30 cm | 500 | 0 | 22000 | 2985343986353195278 |

The combined Fledge test entry imported root_registry, process_roots, process_forest_falls, process_forest_authority, process_forest_placement and process_forest test modules. Filters `root`, `planet falls` and `forest` passed 9, 6 and 10 tests respectively in each mode. The nature_seen lab export passed check in both modes.

## Timing on ARM64

For 500 trees run 32 alternating ground measurements per sample. Discard one warmup, take the median of seven, repeat the executable three times and report the median in ms. The second loop includes importing the ordered snapshot and publishing changed plants. Each run counted 127998 changes in the first loop and 128000 in the second.

| Mode | C++ direct | Fledge direct | C++ staged | Fledge staged |
|---|---:|---:|---:|---:|
| fixed | 1.494 | 1.464 | 2.709 | 2.079 |
| float | 1.518 | 1.443 | 2.721 | 2.087 |

The standalone Fledge Release probe used the timing test body as main and initialized the same three species with the small nature_falls tree constructor, setting z to zero to avoid importing the match host. JIT tests took about 3.61 ms direct and 4.42–4.50 ms staged. These measurements cover the registry workload only. Sorted array insertion at arbitrary positions remains linear and is outside the measurement.

The header qualifies for Ready. C++ consumers still exist. No shared generation, full application build or landing was attempted. Next run the complete module suite and the planet save/replay gate on the integrated branch before switching any remaining native consumers.
