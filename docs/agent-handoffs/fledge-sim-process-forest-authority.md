# TerraWeave authority for planetary forests

Implementation 14e8f2223e.

Branch `codex/nemi-dec29-port`, starting revision `790e57135a`.
Engine progress is 31.3% switched and 55.8% written.

## Scope and comparison

`engine/fledge/game/process_forest_authority.fdg` implements the v2
resource in TerraWeaveEcsAuthority.h for WorldProcessesPlanetForestPipeline.h.
Call `install(r,recipe,plants)` with the exact topology recipe and
supported plants from map placement. The installer enforces unique
identities, sorts a copy by species and key, and registers the persistent
resource `terraweave.authority` at version 2. A new overlay starts at
100 cm spacing and -1000000 cm bedrock, as in the planetary installer.

Use `nature_falls.Rooted` for anchors and `nature_falls.Land` for
the live plants and both revisions. Grass clumps with explicit planetary
bindings use the grass root profile. They remain distinct from ground
cover patches. `copy_state` isolates staged edits and `bump` advances
only the state revision, refusing overflow. Read `runtime.state` again
after a restore. Call the match write barrier before out-of-tick edits.

The payload follows TerraWeavePersistence.h and Archive.h, including
the internal v2 tag, bounded recipe, earth revision, sparse heights,
anchors and grass patches. Length checks use the native limits and
minimum bytes per record. RootAnchor and RootState both write key
before species. Only the anchor carries planting height. Both habit
fields use one byte. Record sizes are 20, 121 and 92 bytes respectively.

## Checks and boundaries

Direct checks passed. The filtered interpreter run of
`tests/fledge/modules/process_forest_authority_test.fdg` passed 3/3
in fixed and 3/3 in float. A 292-byte reference was independently
packed from the C++ field declarations using little-endian scalar
formats. Both writing and re-encoding after reading matched all bytes.
Other checks cover duplicate IDs, malformed lengths and version,
revision overflow, plant order, isolated edits, planetary match save
checksum and rollback. C++ source review and independent byte packing
were used here. No native build or CTest was run.

The planetary caller owns topology, root support, ecological stepping
and publication of staged resources. The flat excavation and slope
failure path in the same header is outside this stage. Next connect
the planetary installer, then compare saves in both executables.
The integrator records the final SHA at landing.
