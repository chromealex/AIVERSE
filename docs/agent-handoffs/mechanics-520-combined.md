# Combined gameplay checkpoint · 5.2.0

Branch `feature/aiv520_combined` tracks the eleven exact branch revisions
listed in [the second checkpoint](mechanics-520-progress.md). Its base is
45103a4fff759d4743f994ade0ab6d6487d0719b. Track the existing feature records,
preserve their separate evidence, and run combined consumer checks here.
Integration is experimental. No version branch or release is being changed.

## Selection and integration

The combined branch applies the feature deltas from each checkpoint's
merge base. The version roadmap already tracks all eleven activities.
Keep that source and feed intact. All original feature branches remain
published with their separate commits, records and test logs.

Each new test target is registered once in the appropriate CMake project.
The optional mechanics520_combined target requires AIVERSE_ENABLE_PHYSICS.
Its native fixture in tests/libraries/mechanics520_combined_tests.cpp
includes the public interfaces together. One World verifies same-event
delivery for a CHRONOS proposal and NEXUS, authorization of a GLYPH gate
by an OATH reward, scoped FORENSICS queries, PALIMPSEST history, FOLD
ray traversal, PARALLAX scaling and UMBRA projection. A RESONANCE impulse
enables a POLARIS pair and NEXUS sends an independent impulse through the
same Box3D Scene before exactly one step. The fixture's host explicitly
supplies the same event ID on redelivery. Other hits require distinct IDs.

Portals-rewind 0.4.0 combines CHRONOS, PALIMPSEST and FOLD. The generator,
catalog, aliases, skill and examples share the three APIs. Structural
history adds the structure-destruction dependency. Snapshot kind 176 is
ChronosClip, 177 is PalimpsestHistory. Neither changes another package's
archive. Preserve independent permission, save and world ownership from
the source branches. The combined fixture is a test host only.

## Joint verification

Code 456045bea733a94bc3fb204500a4e4a4c842f1ee on feature/aiv520_combined.
[Exact commands and reported revision](../evidence/mechanics-520-combined.json)
and [log](../evidence/mechanics-520-combined.log.txt). Each of the eleven
feature manifests references this report in addition to its original tests.
The original branch commits remain listed in [the checkpoint](mechanics-520-progress.md).

- The root CMake project configured with physics and registered all 17
  selected test names. A separate tests/libraries Debug build ran 11/11
  focused CTest cases. The root build itself was not compiled in full.
- Apple Clang arm64 direct consumers passed for POLARIS, RESONANCE, UMBRA,
  the POLARIS Scene bridge and NEXUS impulse delivery. The combined consumer
  passed in the default build and with AIVERSE_NUMERIC_FLOAT=1 under ASan
  and UBSan. The vendored Box3D static library was built in Release.
- The combined SPATIUM Metal fixture passed all three filters on Apple GPU.
  Fixed comparisons were exact. Maximum float errors were 2.754e-7 for
  normalized POLARIS force, 1.820e-8 for RESONANCE transfer, 8.289e-8 for
  RESONANCE response and 0.00032918 m for UMBRA projection. Both numeric
  modes accepted 220 of 521 UMBRA support candidates.
- The 153 paths in the code stage were checked against the exact feature
  revisions and integration additions. Single-owner source blobs matched
  the published versions. Changes to shared CMakeLists.txt files, shader
  fixture selection in tests/render/spatium_gpu_fixture.h, feature policy,
  capability status, package guides, skill generators and catalogs are
  integrated. JSON key, CMake name and state-kind collision checks passed.
  Catalogs, routing, gameplay generator, strict skill audit, 49-area registry,
  ECS, layers, site, eleven partial manifests and partial coverage passed.
  The checked version feed remains unchanged.

NOT RUN: full merged-tree Mac quick, Vulkan, GLES, web demos, live
multiplayer, production hosts, Studio, MCP, CI or release checks. No feature
is marked finished. Before any version integration, run the remaining
host-specific scenarios and verify permissions, registration, saves and
platform checks from each delivery record on the actual candidate.

## Gameplay compute registration

Scope the next integration check to the eleven gameplay modules and existing
compute catalog consumers. Compare the twin and numeric guards with the
published baseline. Require separate entries for independent kernels, preserve
the numeric debt limits and exercise automatic switching, profile lookup and
the single-world consumer in both numeric modes. No runtime host is added.
