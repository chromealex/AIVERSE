# Fledge in the engine: core

Support incremental checksum sections, typed primitives and repeated finalization. See [checks](../agent-handoffs/fledge-core-hash-incremental.md).

Filter worker diagnostics and serialize ECS captures on shared storage. See [checks](../agent-handoffs/fledge-core-ecs-threads.md).

Stage fallible snapshot constructors before publishing retained pages or replacing an ECS world. See [checks](../agent-handoffs/fledge-core-ecs-capture.md).

Preserve packed rows in world save files and unpack for array consumers. See [checks](../agent-handoffs/fledge-core-ecs-packed.md).

Read copied ECS pools directly from retained pages until an array or mutable row is borrowed. See [checks](../agent-handoffs/fledge-core-ecs-packed.md).

Make COW mode changes atomic for fallible copy constructors and track shared pool ownership. See [checks](../agent-handoffs/fledge-core-ecs-cow.md).

Exercise rollback of late component pages and resource cells in a combined headless test build. See [checks](../agent-handoffs/fledge-core-ecs-detach.md).

Record owner access to ECS components and resources and exchange worlds with active diagnostics. See [checks](../agent-handoffs/fledge-core-ecs-audit.md).

Allow late ECS registration across snapshot restores and independent world copies with typed access. See [checks](../agent-handoffs/fledge-core-ecs-copy.md).

Register ECS pools and resources at setup, restore shared snapshots, prepare worker writes and query component intersections. See [checks](../agent-handoffs/fledge-core-ecs-registry.md).

Expose the shared decimal reader to the editor, build and command tool packages. See [checks](../agent-handoffs/fledge-core-number-packages.md).

Connect opt-in component change journals to world pools, preserve unsigned ordering and reject lossy drains. See [checks](../agent-handoffs/fledge-core-ecs-journal.md).

Connect bounded volume queries to GridLinks and decode baked static scenes for ground meshes. See [checks](../agent-handoffs/fledge-core-nav-volume-scene.md).

Complete incoming links, runtime switches and directed bounds, verify visibility and build multi-floor meshes from package geometry. See [checks](../agent-handoffs/fledge-core-nav-links.md).

Complete mutable region selectors, off-mesh links, leg-cache ownership and full visit limits for the shared composite planner. See [checks](../agent-handoffs/fledge-core-composite-planner.md).

Pin the reachable simulation source inventory of dynamic project callbacks and validate loaded imports before admission. See [checks](../agent-handoffs/fledge-core-project-imports.md).

Validate project Lua inventories during source kit creation and verify the same inventory offline. See [checks](../agent-handoffs/fledge-core-catalog-kit.md).

Bind module export tables before their methods and guard shared exports against runtime edits. See [checks](../agent-handoffs/fledge-core-project-exports.md).

Share callback closures during synchronous nested project calls and release them at the outer boundary. See [checks](../agent-handoffs/fledge-core-project-closures.md).

Prepare project hook arguments for damage, orders, named checks and build, train and cast admission. See [checks](../agent-handoffs/fledge-core-project-inputs.md).

Deliver named conditions, actions, ability effects and game.after arguments through the shared script scheduler. See [checks](../agent-handoffs/fledge-core-project-calls.md).

Convert project callback state and game.data between VM records and match tables with the original key order, scalar types and omission diagnostics. See [checks](../agent-handoffs/fledge-core-project-tables.md).

Bind anonymous event arguments and missing Lua parameters using the same rules as named callbacks. See [checks](../agent-handoffs/fledge-core-project-arity.md).

Preserve signed 64-bit Lua limits, native trigger periods and generic handler diagnostics. See [checks](../agent-handoffs/fledge-core-project-wide-limits.md).

Verify standalone Strategy from a relocated project with a complete copy of the native factory. See [checks](../agent-handoffs/fledge-core-strategy-copy.md).

Observe the editor rules reader and feed the same lookups to lint, schema and default pruning. See [checks](../agent-handoffs/fledge-core-json-editor.md).

Connect rule readers to original JSON objects and observe typed defaults, traversal and missing keys. See [checks](../agent-handoffs/fledge-core-json-access.md).

Match the tool-facing Json number prefixes and reuse the reader in document rows, model and mechanic tools. See [checks](../agent-handoffs/fledge-core-json-prefix.md).

Complete ordered JSON editing, typed reads, explicit tool access logs and numeric mode checks on the shared game document. See [checks](../agent-handoffs/fledge-core-game-document.md).

Bind scalar captures from checked local NativeLua callback factories at load time. See [checks](../agent-handoffs/fledge-core-twin-hook-factory.md).

Select NativeLua callbacks with short-circuit and/or expressions at load time. See [checks](../agent-handoffs/fledge-core-twin-hook-choice.md).

Capture global NativeLua callback values during loading, preserving aliases when a module replaces the original. See [checks](../agent-handoffs/fledge-core-twin-global-values.md).

Resolve local and global hook destinations independently while loading NativeLua chunks. See [checks](../agent-handoffs/fledge-core-twin-local-targets.md).

Check partial assignment and error order for long state keys against LuaTwin. See [checks](../agent-handoffs/fledge-core-twin-multiple-keys.md).

Validate NativeLua state proxy keys on use, including bracketed writes, array copies and rule names. See [checks](../agent-handoffs/fledge-core-twin-state-proxy.md).

Carry remaining command and script budgets across nested project callbacks. See [checks](../agent-handoffs/fledge-core-project-budget.md).

Count runtime errors across log eviction and rollback, separating command diagnostics from native refusals. See [checks](../agent-handoffs/fledge-core-script-errors.md).

Route project callback print and game.log output through the match script log with native tick labels and history limits. See [checks](../agent-handoffs/fledge-core-project-log.md).

Record reversible relaunch traces on the paused Fledge match, compare the restored build and sample native fields by module ID. See [checks](../agent-handoffs/fledge-core-match-relaunch.md).

Connect paused object and logic transactions to the Fledge match, including component inspection, rules reload and guarded rollback. See [checks](../agent-handoffs/fledge-core-live-patches.md).

Read protected actor packs using the existing authenticated codec and host approval of the build digest. See [checks](../agent-handoffs/fledge-core-pack-access.md).

Code: navigation, spatial search, geometry, `core`, `data`, `pack`, `bake`, `i18n`, `markup`, `meta`, `roads`, `mods`, `atlas`, `assets`, `pulse`, `livepatch`, `collab`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| [Standalone spatial tests](../agent-handoffs/fledge-core-box-library.md) | `box_search.fdg` | Run the existing box index parity fixture in the library build after the spatial headers moved |
| [Disk project paths](../agent-handoffs/fledge-core-actor-pack-root.md) | `game/actor_content.fdg`, `pack_reader.fdg` | Reuse the selected entry for verified reads. Resolve disk roots lexically before looking up open packs, adjacent chunks and loose files. Retain the injected file namespace |
| [Adjacent actor pack chunks](../agent-handoffs/fledge-core-actor-pack-mount.md) | `game/actor_content.fdg`, `pack_reader.fdg` | Attach local chunks at reader construction for the headless actor runner and actor authority. Keep cache-driven reads live |
| [Open pack reader](../agent-handoffs/fledge-core-pack-reader.md) | `engine/fledge/pack_reader.fdg`, `game/actor_content.fdg` | Open validated directories, read and verify entries, attach chunks and resolve ordered mounts for open content |
| [Protected pack writer](../agent-handoffs/fledge-core-pack-sealed.md) | `engine/fledge/pack_writer.fdg`, `pack_reader.fdg` | Seal files and the table of contents through a callback of the host that has the key. List a protected pack without its key |
| [Open pack publication](../agent-handoffs/fledge-core-pack-publication.md) | `engine/fledge/pack_writer.fdg` | Publish an ordinary pack or a base and chunks with per-file replacement |
| [Open pack writer](../agent-handoffs/fledge-core-pack-writer.md) | `engine/fledge/pack_writer.fdg` | Collect inputs and build ordinary or split packs. Compare bytes, budgets and compression across worker counts |
| [Native writer compression](../agent-handoffs/fledge-core-pack-compression.md) | `engine/fledge/pack_compression.fdg` | Compute checksums, level rules and independent compression jobs for PackWriter |
| [Apple presentation checks](../agent-handoffs/fledge-core-presentation-sums-mac.md) | `bake.fdg`, `capture_rig.fdg`, `road_view.fdg` | Compare native adapter sums for light probes, captured motion and road uploads. Track earlier kernels separately |
| [GameCore ORCA snapshots](../agent-handoffs/fledge-core-orca-snapshot.md) | `game/match_run.fdg` | Finish pending movement plans before publishing a shared checkpoint, keeping the copy of the world deferred until its first write |
| Pictures of roads: tiles of the materials, painted marks, strips over edges and seams, carriageways with their lines | `engine/fledge/road_paint.fdg` | C++ of `engine/roads/RoadKit.cpp` |
| Lamps, trees, signs, shelters and other simple shapes along roads | `engine/fledge/road_shapes.fdg` | C++ of `engine/roads/RoadKit.cpp` |
| Shape of a road network: sampled lines, branches from lanes, junctions, side gaps, bridges and tunnels, bays, wear, checks, covered cells | `engine/fledge/road_net.fdg`, `road_rows.fdg` | `buildRoadGeometry` and `rasterizeRoads` of `engine/roads/RoadNet.cpp` |
| Meshes of roads: carriageways, curbs, verges, bays, barriers, bridges, tunnels, junctions, paint, wear, puddles, props, heights for wheels, merging of small networks | `engine/fledge/road_model.fdg` with `road_mesh`, `road_strips`, `road_marks`, `road_wear`, `road_boxes` | `Mesher` and the helpers of `engine/roads/RoadView.cpp` |
| Roads in a running view: the wet film, puddles that fill one by one, the height under a wheel; the look of the materials of roads and of their bridges; samples, nearest places and decks of one road | `engine/fledge/road_rain.fdg`, `road_stuff.fdg`, `road_lines.fdg`, called through `engine/roads/fledge/` | the same in `engine/roads/{RoadView,RoadKit,RoadNet}.cpp` and `RoadBridgeAdapter.h` |
| Ways on grids: cheapest, by jump points, with free turns, over regions, fields of costs, straightening, searches that stay while the grid changes, agents that never meet | package `navigation` of Fledge; on the GPU `grid_field.fdg`, `grid_paths.fdg`, `grid_planner.fdg`, `groups.fdg`, tested in Fledge (`tests/fledge/kernels/grids.fdg`, `crowds.fdg`) | `BidirectionalSearch.h`, `GridJumpPoint.h`, `GridAnyAngle.h`, `IncrementalPath.h`, `MultiAgentPaths.h` `GridPathfinding.h`, `GpuGridNavigation.h`, `GpuGridPathQueries.h`, `GpuNavGroups.h`, `GpuNavFunnel.h`, `GpuGraphSearch.h` in `engine/nav` |
| Documents of roads: the kinds that come with the engine, those of a game, the network of a map, both ways | `engine/fledge/road_types.fdg`, `road_data.fdg`, `data_fields.fdg` | parsers and writers of `engine/roads/RoadTypes.cpp` and `RoadNetworkData.cpp` |
| Roads as a game shows them: a new state beside the shown one, models, sheets, rain, the ghost of an editor, bridges of the generator, decks, the promise to the shadow of the sun | `engine/fledge/road_view.fdg`, `road_kinds.fdg`, `road_bridge.fdg`, `road_decks.fdg`, `sun_solids.fdg` | nothing yet: waits for its callers |
| Units, frames of coordinates, recordings of signals, volumes of samples in packs; only Fledge uses them, so they have no C functions | `engine/fledge/units.fdg`, `frames.fdg`, `recordings.fdg`, `volumes.fdg` | `PhysicalUnits.h`, `CoordinateFrames.h`, `TimeSeries.h` of `engine/core`, `engine/pack/Volume*` |
| Matrices, systems of equations, QR, integration, roots, checked curves | package `linear` of Fledge | `FixedMatrix.h`, `FixedLinear.h`, `FixedQR.h`, `FixedNumerical.h`, `FixedCurves.h` |
| Navigation mesh from triangles | package `navigation` of Fledge, `engine/fledge/nav_ground.fdg`, `NavGround.h`; on the GPU `engine/compute/shaders/nav_layers.fdg` | `NavMeshGeneration.h`, `GpuNavGeneration.h`, `nav_field.fdg`; `PathScheduler.h`, now `navigation/queue`, comes back when the pins of the packages go up |
| Ways between circles; following a way on a mesh, steering | packages `navigation/circles`, `mesh`, `crowd` of Fledge; on the GPU `engine/compute/shaders/circles.fdg` and `corridor.fdg`, tested in Fledge (`tests/fledge/kernels`) | `CircleNavigation.h`, `PathCorridor.h`, `Steering.h` and their GPU versions |
| The services of a game: shops and money, quests, passes, daily rewards, friends, clans, chats, boards, items, tournaments, chests, research, wars, ratings, matchmaking and the rest of docs/meta-service.md; the check of their definitions; experiments with difficulty | `engine/fledge/meta_*.fdg`; `engine/meta/Service.{h,cpp}` holds the state for hosts in C++ | 40 files of `engine/meta`. Client.h, Backend.cpp and MsgPack.cpp are still C++ |
| Texture atlases at runtime: the list of textures, `.rtex` pages, texels of a mesh, pictures taken out of a page, textures by their paths | `engine/fledge/atlas_pages.fdg`, `texture_library.fdg` (waits for its callers); the packer is package `atlas` | the same in `engine/atlas/AtlasFormat.cpp` |
| PULSE, the flight recorder: frames before and after a slow one, their names, parts and loading, whose work it was, history, lines of JSON. No C functions; it waits for its callers, see below | `engine/fledge/flight.fdg` | will replace `engine/pulse/{Recorder,Observations,SourceScopes,Identity,PlatformTiming}.h` and the name check of `LuaScopes.h` |
| A change of a running game that stands still: it is offered, looked at, kept or taken back; proposals of a person on the device; who may change things. No C functions; it waits for its callers, see below | `engine/fledge/live_session.fdg` | will replace `engine/livepatch/{LivePatchSession,LocalProposal,StudioObjectAuthority,PausedFrame}.h` |
| What changes and both ways of it: materials, looks of types and things, shaders, textures with their work on a thread; models, sounds, texts of the interface; effects, effects of things, what the picture goes through; ground, new types, settings. The same | `engine/fledge/live_looks.fdg`, `live_files.fdg`, `live_effects.fdg`, `live_ground.fdg` | will replace the files of `engine/livepatch` that are named below |
| Player mods: manifests, versions, trust, load order, conflicts, merge patches | `engine/fledge/mods.fdg`; `engine/mods/Mods.{h,cpp}` holds the result for the client | `engine/mods/Ed25519.{h,cpp}` and the rules of `Mods.cpp` |
| MessagePack | `engine/fledge/msgpack.fdg` | `engine/meta/MsgPack.cpp` |
| Ways in three dimensions: cheapest, with free turns, over regions, fields of costs, lines, straightening | package `navigation` of Fledge, `engine/fledge/space_ways.fdg`, `SpaceWays.h` | `SparseVolumeHierarchy.h`, `SparseVolumeFlowField.h`, `SparseVolumeAnyAngle.h` and the search of `VolumeNavigation.h` in `engine/nav` |
| Ways through any graph: the cheapest, costs from everywhere to goals, long ways over groups, a graph that stays and is read again where the world has changed. **Moved, waits for its callers** (caves, a match) | `engine/fledge/graph_ways.fdg`, in a match `engine/fledge/game/graph_search.fdg` | `GraphSearch.h`, `GraphHierarchy.h`, `GraphRegionCache.h` in `engine/nav`, which go with the last C++ that includes them |
| Ways through air and water: a box of cells from boxes, lines, the cheapest way with few turns, with joins. **Moved, waits for its callers** (`nemilib/bots/VolumeNav.h`) | `engine/fledge/air_ways.fdg` | `engine/nav/VolumeNavigation.h` |
| The navigation of a match: grid of the map, links, ways over regions, questions for ways. **Moved, waits for the switch of the game layer** | `engine/fledge/game/map_grid.fdg`, `grid_links.fdg`, `composite_planner.fdg`, `path_request_queue.fdg`; cell-only queries use `navigation/queue` separately | `MapGrid.h`, `GridLinks.h`, `CompositePlanner.h`, `PathRequestQueue.h` in `engine/nav` |
| Ways over a sphere: cheapest, with a coarse search first, fields of costs, straight walks, straightening, round routes, coarser spheres | package `navigation` of Fledge, `engine/fledge/sphere_tables.fdg` for the kernels (`tests/fledge/kernels/cells.fdg`, `sphere_walks.fdg`) | `SphereNavigation.h`, `SphereNavigationLod.h`, `SphereRoute.h`, `GpuSphereNavigation.h` in `engine/nav` |
| Ways over the cells of the map grid, flat or on bodies in space: possible steps, room, straight lines, cheapest ways in parts, long ways over tiles, fields of costs, tables for the GPU | `engine/fledge/map_steps.fdg`, `map_ways.fdg`, `map_flow.fdg`, `map_tables.fdg`, `MapWays.h` | `CellGridSearch.h`, `CellHpa.h`, `CellClusterHpa.h`, `CellFlowField.h`, `CellRouteGraph.h`, `GridStepMasks.h`, `GpuCellSearch.h` in `engine/nav`, `engine/game/MapHpaSphere.cpp` |
| Hashes (BLAKE2b, SHA-512), hidden bytes (XChaCha20-Poly1305), signatures (Ed25519) | `engine/fledge/blake.fdg`, `sealing.fdg`, `signing.fdg`, `Secrets.h` | `third_party/monocypher`, SHA-512 and base64 of `engine/mods/Ed25519.cpp` |
| Trees of boxes and points for kernels, the nearest points, when boxes that move touch | package `spatial` of Fledge (`kd`, `rtree`, `contacts`, `rays`, `motion`, `changes`, `neighbors`, `bvh`), `engine/fledge/space_rows.fdg`; on the GPU `near_points.fdg`, `loose_tree.fdg`, `swept_boxes.fdg` | `KdTree.h`, `RTree.h`, `SpatialTree.h`, `SweptBroadphase.h`, `GpuRTree.h`, `GpuLooseOctree.h`, `GpuKdTreeKnn.h`, `GpuBoxTree.h`, `GpuSweptContacts.h`, `RayPacket.h`, `MotionBvh.h`, `PairEvents.h`, `InterestManagement.h`, `IncrementalVisibility.h`, `NeighborList.h`, `ParallelQueryBatch.h`, `engine/fledge/SpaceIndex.h` |
| Search for boxes of whole numbers: a list, a grid, levels of grids or a tree, chosen by the number and the size of the boxes; trees whose worst parts are built again | `engine/fledge/box_search.fdg` over the package `spatial` (`bvh`, `cells`, `curve`) | `Bvh.h`, `Spatial.h`, `AdaptiveSpatial.h`, `HierarchicalSpatial.h`, `SortedCellGrid.h`, `SpaceFillingCurve.h`, `BudgetedPointBvh.h` in `engine/spatial`; `BoxIndex.h` serves the C++ of water, land, EVOLVE and anatomy until they move |
| Cells: which ones a box or a segment touches, for whole numbers and floats; what is in which cell; boxes, balls and rays against planes, sides of a view and boxes, points in polygons | `engine/fledge/grid_walks.fdg`, `cell_stores.fdg`, `plane_tests.fdg`, `screen_box.fdg`; rays through cells: `voxel_ways.fdg`; what eyes see from room to room: `geometry/rooms` | `GridSegment.h`, `ExactIntegerMetric.h`, `FixedGridRay.h`, `FloatCellRange.h`, `CenterCellClusters.h`, `SparseCellBuckets.h`, `SortedCellEntries.h`, `MedianSplitHierarchy.h`, `HomogeneousClip.h`, `HzbOcclusion.h`, `PortalVisibility.h` in `engine/spatial` |
| Triangulations, the smallest ball around points, convex hulls, a mesh as cubes and as convex parts, boxes turned to fit | package `geometry` of Fledge (`delaunay`, `exact`, `ball`, `hull`, `parts`, `fit`, `rooms`); on the GPU `delaunay_fan.fdg`, `convex_hull.fdg`, `mesh_voxels.fdg` | `Delaunay2.h`, `GpuDelaunay2.h`, `ConvexHull3.h`, `GpuConvexHull.h`, `ConvexDecomposition.h`, `GpuMeshVoxelizer.h`, `BoundingSphere.h`, `Tetrahedralization.h`, `PotentiallyVisibleSet.h` in `engine/spatial`, `engine/fledge/Delaunay.h` |
| Trees of boxes that the GPU builds itself; trees packed into few bytes | `engine/fledge/ploc_rows.fdg`, `packed_rows.fdg`; on the GPU `ploc_tree.fdg`, `packed_bvh.fdg`, tested in Fledge (`tests/fledge/kernels`) | `GpuPlocTypes.h`, `GpuPlocBuild.h`, `CompressedWideBvh.h` in `engine/spatial` |
| Points on a sphere; the distance to many bodies; trees that get better after their boxes have moved | packages `spatial/kd`, `spatial/bvh`, `engine/fledge/space_rows.fdg`, `float_tree.fdg`; on the GPU `sphere_index.fdg`, `sdf_bvh.fdg`, `box_rotations.fdg`, tested in Fledge | `SphereIndex.h`, `SdfPrimitiveBvh.h`, `BvhRotations.h` and their GPU parts in `engine/spatial` |
| The shadow of the sun in parts and who throws a shadow into them; what large things hide; what eyes see from room to room | `engine/fledge/sun_parts.fdg`, `occlusion.fdg`, `geometry/rooms` with `room_rows.fdg`; on the GPU `shadow_casters.fdg`, `occluders.fdg`, `depth_pyramid.fdg`, `portals.fdg`, tested in Fledge | `CascadedShadowCulling.h`, `ShadowCasterCulling.h`, `CpuOcclusionRaster.h`, the pyramid of `HzbOcclusion.h` and their GPU parts in `engine/spatial` |
| Trees of voxels, values in bricks, and ways through such spaces on the GPU | packages `spatial/voxels`, `spatial/bricks`, `navigation`; `engine/fledge/brick_rows.fdg`, tested in Fledge | `SparseVoxelOctree.h`, `SparseBrickVolume.h`, `SparseNavVolume.h` and their GPU parts |
| Which boxes a view sees, and what it keeps of that until the next frame | `engine/fledge/kept_seen.fdg`; on the GPU `kept_query.fdg`, tested in Fledge | `TemporalVisibilityTypes.h`, `GpuTemporalVisibility.h` in `engine/spatial` |
| Which lights reach which part of the view | `engine/fledge/light_cells.fdg`; on the GPU `light_clusters.fdg` | `ClusteredLightGrid.h`, `GpuClusteredLights.h` in `engine/spatial` |
| Which squares of a quadtree to draw; boxes that are turned; boxes of a level for physics | `engine/fledge/quadtree.fdg`, `turned_boxes.fdg`, `static_boxes.fdg` | `QuadtreeLod.h`, `OrientedBox.h` in `engine/spatial`, `StaticBoxOrientation.h` in `engine/physics` |
| A paused game that goes on in a new build, and the comparison of two builds | `engine/fledge/relaunch.fdg`, `engine/fledge/game/match_relaunch.fdg` | `engine/livepatch/Relaunch.h`, `Relaunch.cpp`, `NativeParity.h` |
| What a change of a running game may ask for: addresses and payloads from outside | `engine/fledge/patch_payloads.fdg`; `engine/fledge/PatchPayloads.h` for C++ | the parsers in `engine/livepatch/*Patch.h`; the transactions stay there |
| Grass of a patch: blades, stems and heads, their levels, fire and snow | `engine/fledge/grass_patch.fdg`, `meadow.fdg`, `engine/render/GrassPatch.cpp` | the algorithms of `engine/render/TerraWeaveGrassRender.h` |
| Models of trees: levels, one model for every branch, for a whole tree, grown and bare trees with pictures of leaves and bark, a tree that ages | `engine/fledge/tree_model.fdg`, `engine/render/TreeModel.cpp` | the bodies of `TerraWeaveModelAdapter.h`, `TerraWeaveGrownTreeModel.h`, `TerraWeaveArborLifeModel.h` in `engine/render`, of `TerraWeaveBranchLod.h` in `engine/world` |
| Rocks, levels of a square of ground, bodies of trunks | `engine/fledge/rock_model.fdg`, `ground_levels.fdg`, `trunks.fdg` | the bodies of `TerraWeaveRockModel.h`, `TerraWeaveTerrainLod.h` in `engine/render`, `TerraWeaveTreeColliders.h` in `engine/world` |
| The open sea: amplitudes of its waves a few rows at a time, the largest waves, the height at one place | `engine/fledge/sea_waves.fdg`, `engine/render/fledge/SeaWaves.cpp` | the algorithms in `NereidSeaSpectrum.h` and `NereidSeaHeight.h` of `engine/render` |
| The land near the horizon as the bytes of a file | `engine/fledge/horizon_archive.fdg`, `engine/world/fledge/HorizonArchive.cpp` | the format code of `engine/world/TerraWeaveHorizonArchive.h` |
| Content packs: names and patterns, the table of contents read and written, what goes to which file of a split pack, the report of sizes | `engine/fledge/pack_file.fdg` | the format code of `engine/pack/Pack.cpp` and `PackWriter.cpp`; native callers, keys and sealing still use C++ |
| [Local package files](../agent-handoffs/fledge-media-pack-cache.md) and [verified split packs](../agent-handoffs/fledge-media-chunk-store.md) | `pack_cache.fdg`, `chunk_store.fdg` | Native hosts still use Pack and the platform transfer callbacks |
| Chunks that a game fetches: addresses, what happens to each file in a round, mirrors after a fault, progress; the newest cached package | `chunk_loads.fdg` | the state machine of `engine/pack/Chunks.cpp`, `Packages.h`; chunk_store handles local transfers, hashing and moving files. The host supplies network access |
| The key of a protected build: its masks and order in the program, requests and answers of the key server | `key_lock.fdg` | `engine/pack/ProtectedKey.cpp`; what is compiled in and the system stay there. Keys are only written into memory of the host |
| Files of a folder for a pack | `pack_folder.fdg` (`fs` of std) | the walk of `PackWriter::addDirectory` |
| Web requests of Linux (libcurl) and Windows (WinHTTP), both found while the program runs; addresses, header lines | `engine/system/fledge/http_curl.fdg`, `http_windows.fdg`, `http_text.fdg` | `HttpCurl.cpp`, `HttpWin.cpp`, `HttpAndroid.cpp`; `engine/system/http/HttpNative.cpp` keeps threads and files for the three |
| Archives of other formats: manifests of unpackers, which one reads a file, one run of its program for each question, files of a folder without links, a new plugin | `tools/nemibuild/fledge/unpackers.fdg` (library of nemibuild, `fs`, `process` and `json` of std) | `engine/pack/Unpacker.{h,cpp}`; `tools/nemibuild/Unpackers.cpp` hands the files to packs |
| How far points are from a closed mesh, volumes of that, trees over boxes for kernels | package `geometry/distance`; `engine/fledge/mesh_field.fdg`, `float_tree.fdg` | `MeshDistanceQueries.h`, `MeshDistanceGrid.h` in `engine/bake`, `MeshSdf.h`, `GpuMeshSdf.h`, `FloatBoxHierarchy.h` in `engine/spatial` |
| Baked light: regions and pages, the surface behind each texel, paths of light, smoothing, the pictures, probes | `engine/fledge/light_bake.fdg` | `Denoise.cpp`, `BakerProbes.cpp` and the algorithms of `Baker.cpp` in `engine/bake`; threads and scene building are still C++ |
| Folders of baked light (`lightmap.json`, probes of 16 bits, receivers of Unity), settings of a bake, the mesh and colours of the ground, where receivers lie | `engine/fledge/bake_files.fdg`, `bake_ground.fdg`; numbers of 16 bits: `radiance.fdg` | the readers and writers in `engine/bake/{LightmapData,LightmapWrite,BakeScene,CapturedBake}.cpp`, `Half.h`; pictures, files and models are still C++ |
| Meshes that break or are cut: pieces around a blow, panes of glass, planes, new sides, joints, mass, neighbours | package `geometry` of Fledge, `engine/fledge/breaking.fdg`, `Breaking.h` | `engine/geometry/fracture`; the glue to turned boxes, convex hulls and convex parts comes back when those move into the package `geometry` |
| Triangles for rays | `engine/fledge/ray_tree.fdg`, `RayTree.h` | `engine/spatial/TriangleBvh.h`, `engine/bake/Bvh.h` |
| Units that keep clear of each other (ORCA), flocks, formations | `engine/fledge/crowd_rules.fdg`, `Crowd.h` | `Orca.h`, `Flocking.h`, `Formations.h` in `engine/nav` |
| The hierarchy of a scene: what hangs on what, and where everything stands because of it | `engine/fledge/scene_tree.fdg`, `ecs.fdg`, `engine/sim/fledge/SceneTree.cpp` | the algorithms of `engine/sim/SceneHierarchy.h` |
| Angles of the simulation: sine, cosine, tangent, bearing, arc sine and cosine in turns | `engine/fledge/real.fdg` | nothing yet: `engine/core/FixedMath.cpp` stays until no C++ calls it |

## For code of all areas

- `real.Real` has the numbers and the angles of `engine/core/Fixed.h` and `FixedMath.h` for both numeric modes, to the bit. The
  CTest `fledge_turns` compares them with the C++.
- `engine/core/Random.h` is `random.pcg(seed, stream)` of the standard library, with the same numbers.

- Arrays that C++ gives are read in place. Code that writes to one must take a `copy` first, else it changes the memory of the caller.

- `vectors.fdg` has points in f32 with their operators for geometry and pictures.
- Exported types have their names without a module in `generated/nemi_fdg.h` until two modules have the same one: a new type can rename an old
  one (`Box` became `outline_Box`). Compile all of `nemi_fledge` after `generate.py`.

- A document that C++ has parsed goes to Fledge as `JsonRows` (engine/data/Json.h), not as text: half the time of writing and parsing it again.
  A loader reads it with `game_rows.fields` and `data_fields`. C++ asks its `Json` for the keys, because `rules_lint` listens there.

## Measurements

Linux x64, one core, old C++ / Fledge in milliseconds: the atlas of marks 107 / 82, the strips over edges 291 / 202, a tile 11 / 9, a
carriageway 45 / 28.

Player mods and atlases (gcc and clang C++ -O2 / Fledge): 30 mods with 3000 files checked 459 / 453, rules with patches of 30 mods 2.1 / 0.40,
one replaced file 0.0028 / 0.0035; a 2048 x 2048 `.rtex` page read 3.3 to 4.0 / 3.7 and written 8.1 / 3.7, a picture of 2000 x 2000 taken out
10 / 2.3, turned 50 / 41, a list of 3000 textures read 3.9 / 4.1 and written 21 / 4.5.

Documents of roads (clang C++ -O2 / Fledge): 20 edges read 0.0157 / 0.0196 and written 0.090 / 0.064, 3000 edges read 13.0 / 6.1 and written
22.8 / 20.0, the kinds of roads 0.171 / 0.114. The small network is slower by the cost of one call of about a microsecond.

Hierarchy of a scene, 100,000 entities in groups of ten (gcc C++ -O3 / Fledge): built 98 / 58, everything placed 23.6 / 24.2, 1000 moved 2.5 / 0.8,
nothing moved 0.0001 both. The numbers are the same to the bit in both number modes.

A pool of the World is one array now even while snapshots share its pages (`engine/core/ECS.h`). With snapshots, before / now in microseconds:
a loop over two components of 10,000 entities 125 / 92, 10,000 single accesses 55 / 40, loop and snapshot 133 / 132, 100 new and removed entities and a
snapshot 23 / 20, 1 % changed and a snapshot 17 / 18. Going back to a snapshot copies what differs at once (2 / 9) instead of at the next access. A world of
100,000 entities that all change between two snapshots takes 2.0 ms instead of 1.5, because its data no longer fits the cache when the snapshot reads it.

### Colliders of a world

`world_solids.fdg` behind `SpatialWorld`: nanoseconds, C++ / Fledge, gcc, one call through the class.

| Solids | 20 | 2,000 | 50,000 |
|---|---|---|---|
| a box put again | 205 / 165 | 698 / 174 | 1536 / 271 |
| `query` of a small box | 64 / 165 | 258 / 139 | 12452 / 570 |
| `cast`, 3 units | 107 / 189 | 347 / 310 | 13125 / 785 |
| the bounds of an id | 4 / 67 | 64 / 68 | 197 / 182 |
| a loop over all right after a change | 209 / 791 | 15276 / 58644 | 1392611 / 2161505 |
| a batch of 100 boxes | 4702 / 5655 | 17979 / 28409 | 19249 / 27016 |
| a copy of the world | 1585 / 4696 | 215505 / 659972 | 15163727 / 20822553 |

### Materials of the ground

`ground_words.fdg` (the words of painted cells, their pictures near and far, the places of textures) and `ground_relief.fdg` (the relief that the
textures give the ground). C++ / Fledge, gcc, a map of 40,000 painted cells: the picture of 256x256 cells 4.05 / 3.37 ms, 16 far levels 101 / 32 ms, the
table of places 175 / 103 us, one word 135 / 145 ns, one place 29 / 27 ns.

### Boxes on the graphics device

`box_tests.fdg` (boxes against a box or a cone of sight), `box_trees.fdg` (grids, trees of 4 and 8, small nodes, trees in the order of a curve, mending them),
`box_gpu.fdg` (the same searches on a device), `jump_flood.fdg`, `near_points.fdg` (neighbours within a radius, on both), `geodesic.fdg` (cells under a
direction). `engine/spatial/Gpu*.h` keep only the layouts and thin classes; `engine/spatial/fledge/BoxTrees.cpp` and `BoxGpu.cpp` cross over.
A recording device got the same calls from the old and the new code in 3,400 random runs with refused calls, missing and short buffers; 13,440
random questions on the CPU gave the same bits. One difference on purpose: the search on a geodesic sphere refuses a missing list of neighbours, which
the C++ handed to the device.

C++ / Fledge, gcc -O2 / -O1, ms, 65,536 boxes: a grid 29 / 35, a tree 28 / 40, sorting along the curve 34 / 5.7, 64 seeds flooding 128 x 128 cells 2.8 / 6.3, neighbours
of 20,000 points 101 / 81, the 16 nearest 113 / 69, 1000 searches handed to a device 1.3 / 1.5.

`morton_routes.fdg` says what a tree that stays on the device needs after a change (nothing, some leaves, all boxes, a new tree) and when a trial may start,
`route_costs.fdg` keeps what the ways cost and prefers one only after measurements; `engine/spatial/fledge/Routes.cpp` crosses over. 300,000 random
steps, trials, measurements and choices gave the same bits as the C++. C++ / Fledge, gcc -O2 / -O1, us: a step of 16 boxes 1.1 / 1.1, 512 38 / 17, 4096
378 / 142; a choice without a step 0.000 / 0.009 (it was inline).

### Open sea

Vegetation, C++ / Fledge, gcc -O2, ms: 4,000 patches of grass 274 / 265; 400 rocks 870-920 / 294-363; 300 squares of ground 60 / 57-65; 200,000 trunks
17 / 11; 180 models of trees with levels 2735 / 2771; 32 grown trees 3332-5086 / 3399-4977; keys of ageing trees and 40 steps between them 467-478 /
537-619 (**slower, 1.1-1.3x**: `makeArborLifeKeys` or `blendArborLifeKeys`, not measured apart). Other builds ran on the machine.

`sea_floor.fdg` (the bed around the eye) and `sea_look.fdg` (what the shaders are told): `prepare` of 2,120 frames, C++ / Fledge, gcc, 7.8 / 7.4 s with a
ground that costs most of it.

`strata_gpu_rows.fdg` writes a STRATA model as the kernels of the graphics card read it (`packGpuMetadata`).
`strata_cull.fdg`, `strata_mask.fdg` and `strata_scene_tree.fdg` choose clusters of STRATA on the device, make the mask that skips instances, and keep the
trees for it from frame to frame (`engine/render/StrataGpuCulling.cpp` has the rows and kernels; `StrataSpatialSnapshotGpu.h` and `StrataSpatialBatchMask.h`
only know whose scene it is). 1.8 million random operations in 1,500 runs with refused uploads, dispatches and buffers: every buffer, upload, kernel, number
and receipt as with the C++. One difference: the kernels of a mask are made once for all three storages, not once for each. The parity tests on Vulkan
(lavapipe) pass; Metal is not run.

`strata_frontier.fdg` chooses the clusters that all pictures of a frame draw together, makes draws of neighbours, and packs the indices that the
processor keeps; `StrataPortableRender.cpp` has the buffers, the models and the receipts. `strata_debug.fdg` draws clusters as boxes, edges and
triangles. `tests/fledge/strata_draw.cpp` has the result of the old C++; 12,000 more models with 116,000 prepared draws gave the same bits.

## Ready, waits for its callers

- `engine/pack/Chunks.cpp`: `chunk_store.fdg`, `chunk_loads.fdg` for transfers, verification, mounting and retries.
- `engine/pack/Chunks.h`: `chunk_store.fdg` for the manager and fetch callbacks. Platform HTTP and Android VM setup remain external.
- `engine/pack/Sha256.h`: `digests.fdg`, `chunk_store.fdg` for the pack digest and hex helpers.

- `engine/pack/Pack.cpp`: `pack_reader.fdg`, `pack_access.fdg` for open and protected packs, chunks and mounts. The key, its mask and its wiping belong to the host behind `Access`. [Checks](../agent-handoffs/fledge-core-pack-sealed.md).
- `engine/pack/Pack.h`: `pack_reader.fdg`, `pack_file.fdg`. `listed` shows a protected pack with an open table without its key.
- `engine/pack/PackWriter.cpp`: `pack_writer.fdg`, `pack_compression.fdg`, `pack_folder.fdg` for ordinary, split and protected packs. [Checks](../agent-handoffs/fledge-core-pack-sealed.md).
- `engine/pack/PackWriter.h`: `pack_writer.fdg`.
- `engine/pack/FileCopy.h`: `pack_cache.fdg` for replacing and copying package files.
- `engine/pack/Packages.h`: `pack_cache.fdg`, `chunk_loads.fdg` for installed versions and package roots.

- `engine/nav/VolumeNavigation.h`: game/volume_navigation.fdg binds GridLinks and unsigned search limits to air_ways.fdg and navigation/volume, preserving raw cells, incoming links and partial paths. [Checks](../agent-handoffs/fledge-core-nav-volume-scene.md).
- `engine/nav/StaticMeshScene.h`: game/static_mesh_scene.fdg validates a single baked static mesh and feeds triangles to game/ground_mesh.fdg. [Checks](../agent-handoffs/fledge-core-nav-volume-scene.md).
- `engine/nav/GridLinks.h`: game/grid_links.fdg owns directed incidence, runtime switches, traversal ticks, kernel words, both bounds and graph overlays. [Checks](../agent-handoffs/fledge-core-nav-links.md).
- `engine/nav/GridLineOfSight.h`: game/grid_line_of_sight.fdg checks side cells in order and pulls visible path indices. [Checks](../agent-handoffs/fledge-core-nav-links.md).
- `engine/nav/NavGround.h`: game/ground_mesh.fdg connects the navigation/ground floors and steps to game/nav_mesh.fdg with the same area and height conventions. [Checks](../agent-handoffs/fledge-core-nav-links.md).
- `engine/nav/CompositePlanner.h`: `game/composite_planner.fdg` for mutable regions, crossings, links, ordered A* and smoothing, including owner-managed leg caches. [Native comparison](../agent-handoffs/fledge-core-composite-planner.md).
- `engine/nav/MapGrid.h`: `game/map_grid.fdg`, `game/map_grid_sphere.fdg`, `game/map_hpa.fdg` and `game/flow_field.fdg` for the grid, telemetry, modes and queued ways.
- `engine/nav/PathRequestQueue.h`: `game/path_request_queue.fdg` for immediate mobile requests and budgeted MapPathJob searches. The Fledge interfaces are specialized to the two engine uses.

- `libraries/include/nemilib/world/WorldProcessesPlanetForestPipeline.h` uses `game/process_forest.fdg` for ordered forest batches.
- `libraries/include/nemilib/world/EvolvePlanetNaturalFalls.h` uses `game/process_forest_falls.fdg` and `game/process_consequences.fdg`.
- `libraries/include/nemilib/world/PlanetForestPendingDelivery.h` uses `game/process_forest_falls.fdg` for outstanding receipts.
- `libraries/include/nemilib/world/EvolvePlanetForestRetirement.h` uses `game/process_forest_falls.fdg` for spent bodies.

- `engine/world/EvolvePlanetDeadwood.h` uses `game/process_deadwood.fdg` and `game/process_forest_placement.fdg`.
- `libraries/include/nemilib/world/EvolvePlanetNutrients.h` uses `game/process_deadwood.fdg` and `dead_wood.fdg`.
- `libraries/include/nemilib/world/EvolvePlanetForestEcology.h` uses `game/process_ecology.fdg` and `forest.fdg`.
- `libraries/include/nemilib/world/EvolveClimateProjection.h` uses `game/process_climate.fdg` to cap light and fertility.

- `engine/world/EvolvePlanetRootSupport.h` uses `game/process_roots.fdg` for root support and fall delivery.
- `libraries/include/nemilib/world/FracturePlanetFoundation.h` uses `game/process_foundation.fdg` for anchor reconciliation.
- `libraries/include/nemilib/world/NereidPlanetSedimentTransport.h` uses `game/process_sediment.fdg` and `shore.fdg`.
- `libraries/include/nemilib/world/NereidPlanetBankErosion.h` uses `game/process_bank.fdg` and `game/process_banks.fdg`.
- `libraries/include/nemilib/world/WorldProcessesPlanetBankPipeline.h` uses `game/process_bank_config.fdg` and `game/process_banks.fdg`.

- `engine/world/PlanetTerrainWater.h` uses `game/nereid_sphere_water.fdg` and `game/process_water.fdg`. Native bank and sea consumers still include the header.

- `engine/world/WorldProcessSurfaceFrame.h` uses `game/process_frame.fdg` in planetary matches. Native callers still include the header.
- `libraries/include/nemilib/world/AetherPhysisStratification.h` uses `game/process_stratification.fdg` in planetary matches. Native callers still include the header.
- `libraries/include/nemilib/world/CrowdGameCoreSurface.h` uses `game/process_crowd_surface.fdg` in planetary matches. Native callers still include the header.
- `libraries/include/nemilib/world/ImprintSurfaceTrails.h` uses `game/process_imprint_surface.fdg` in planetary matches. Native callers still include the header.
- `libraries/include/nemilib/world/GranularSurfaceField.h` uses `game/process_granular.fdg` in planetary matches. Native callers still include the header.
- `engine/world/CrowdEcs.h` uses `game/process_crowd.fdg` in flat matches. Native callers still include the header.
- `engine/world/ImprintEcs.h` uses `game/process_imprint.fdg` in flat matches. Native callers still include the header.
- `engine/world/EvolveEcs.h` uses `game/process_evolve.fdg` in flat matches. Native callers still include the header.
- `libraries/include/nemilib/world/CrowdRoutes.h` uses `game/process_crowd.fdg` in flat matches. Native callers still include the header.
- `libraries/include/nemilib/world/ImprintCrowdBridge.h` uses `game/process_imprint.fdg` in flat matches. Native callers still include the header.
- `libraries/include/nemilib/world/ImprintTrails.h` uses `game/process_imprint.fdg` in flat matches. Native callers still include the header.
- `libraries/include/nemilib/world/EvolvePhysisBridge.h` uses `game/process_evolve.fdg` in flat matches. Native callers still include the header.
- `engine/world/EchoEcs.h` uses `game/process_echo.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `engine/world/AetherEcs.h` uses `game/process_aether.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `engine/world/MorphEcs.h` uses `game/process_morph.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `engine/world/GranularEcs.h` uses `game/process_granular.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `engine/world/CircuitEcs.h` uses `game/process_circuit.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `engine/world/SocietyEcs.h` uses `game/process_society.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `libraries/include/nemilib/world/CircuitDevices.h` uses `game/process_circuit.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `libraries/include/nemilib/world/SocietyNpcTriggers.h` uses `game/process_society.fdg` and the shared Fledge kernels. Native ECS consumers still include the header.
- `libraries/include/nemilib/mechanics/project/ProjectActions.h`: `game/workshop_actions.fdg` in the standalone Workshop. Native project builds still use this header.
- `libraries/include/nemilib/mechanics/project/PhysicsActions.h`: `game/workshop_physics.fdg` in the standalone Workshop. Native project builds still use this header.
- `libraries/include/nemilib/mechanics/project/PhysicsBindings.h`: `game/workshop_physics.fdg` in the standalone Workshop. Native project builds still use this header.
- `libraries/include/nemilib/mechanics/project/RulesActions.h`: `game/workshop_rules.fdg` in the standalone Workshop. Native project builds still use this header.
- `libraries/include/nemilib/mechanics/project/TimeActions.h`: `game/workshop_time.fdg` in the standalone Workshop. Native project builds still use this header.

The code is in Fledge and gives what the C++ gives (the digests in the tests of the modules are those of the C++); the C++ stays until nobody includes it.
`python3 tools/fledge/module_tests.py` runs these tests.

- `engine/core/Fixed.h`: `real.fdg`, `game/num.fdg`, `game/vec.fdg`
- `engine/core/Fixed.cpp`: `real.fdg`
- `engine/core/FixedMath.h`: `real.fdg`
- `engine/core/FixedMath.cpp`: `real.fdg`
- `engine/core/FixedInterpolation.h`: `eases.fdg`
- `engine/core/CurveKernels.h`: `eases.fdg`
- `engine/core/FixedQuaternion.h`: `quaternions.fdg`
- `engine/core/SweptShapes.h`: `game/swept_shapes.fdg`
- `engine/core/SnapshotDelta.h`: `snapshot_delta.fdg`
- `engine/core/SceneRows.h`: `scene_rows.fdg`
- `engine/core/progression/Progression.h`: `drawing_lots.fdg`
- `engine/core/progression/Loot.h`: `drawing_lots.fdg`
- `engine/core/Hash.h`: `game/digest.fdg`, `game/hash_sections.fdg` (incremental and recorded passes)
- `engine/core/HashPrimitives.h`: `hashes.fdg`
- `engine/core/HotReload.h`: `staged_value.fdg`
- `engine/core/UserData.h`: `user_folder.fdg`
- `engine/core/ApiVersion.h`: `api_version.fdg`
- `engine/core/Random.h`: `game/chance.fdg`
- `engine/core/NumericMode.h`: `game/num.fdg` (`feature("float")`)
- `engine/core/GraphSupportCache.h`: `support_graph.fdg`
- `engine/core/GraphPowerAllocation.h`: `support_graph.fdg`
- `engine/core/Graphs.h`: package `graphs`
- `engine/core/ExactNumber.h`: `$"{v}"` has the same digits; it ends whole numbers with `.0` and writes large ones without an exponent
- `engine/core/Indirect.h`: nothing, it only keeps headers small
- `engine/core/SearchFrontier.h`: `best_first.fdg`
- `engine/core/NativeBytes.h`: `stored_bytes.fdg`
- `engine/core/WorkerPool.h`: `parallel for` of the language, one part of the work for each index; it has threads of its own that wait between calls
- `engine/bake/BakeRows.h`: nothing, it is only for calls
- `engine/bake/BakeScene.h`: `bake.fdg`, `bake_files.fdg`
- `engine/bake/BakeScene.cpp`: `bake.fdg`, `bake_scene.fdg`, `bake_store.fdg`
- `engine/bake/BakerInternal.h`: `bake.fdg`, `light_bake.fdg`
- `engine/bake/Baker.cpp`: `bake.fdg`
- `engine/bake/GpuBaker.h`: `bake_gpu.fdg`
- `engine/bake/GpuMeshDistanceGrid.h`: `mesh_field_gpu.fdg`
- `engine/bake/Half.h`: `radiance.fdg`
- `engine/bake/LightmapData.h`: `bake_files.fdg`, `bake_store.fdg`, `light_bake.fdg`
- `engine/bake/LightmapData.cpp`: `bake_store.fdg`, `light_bake.fdg`
- `engine/bake/LightmapWrite.cpp`: `bake_store.fdg`; PNG files come from std `image`, so their bytes differ, not their pixels
- `engine/bake/LightmapUnwrap.h`: `light_places.fdg`
- `engine/bake/LightmapUnwrap.cpp`: `light_places.fdg`
- `engine/bake/SceneBuilder.h`: `bake_scene.fdg`
- `engine/bake/CapturedBake.h`: `bake_scene.fdg`
- `engine/render/StrataAutoSelect.h`: `strata_costs.fdg`
- `engine/render/StrataTriangleBudget.h`: `strata_costs.fdg`
- `engine/render/StrataFrameStats.h`: `strata_costs.fdg`
- `engine/render/StrataMetalFrameCost.h`: `strata_costs.fdg`
- `engine/render/StrataMetalIcbRoster.h`: `strata_costs.fdg`
- `engine/render/StrataMetalIcbInstanceRows.h`: `strata_costs.fdg`
- `engine/render/StrataBuilder.h`: `strata.fdg`
- `engine/render/StrataBuilder.cpp`: `strata.fdg`
- `engine/render/StrataSeamTopology.h`: `strata.fdg`
- `engine/render/StrataCooked.h`: `strata_model.fdg`
- `engine/render/StrataCooked.cpp`: `strata_model.fdg`
- `engine/render/StrataSourceSeams.h`: `strata_seams.fdg`
- `engine/render/StrataSourceSeams.cpp`: `strata_seams.fdg`
- `engine/render/StrataTree.cpp`: `strata_tree.fdg`
- `engine/render/StrataDiskPages.h`: `strata_disk.fdg`, `strata_pages.fdg`
- `engine/render/StrataDiskPages.cpp`: `strata_disk.fdg`, `strata_pages.fdg`
- `engine/render/StrataStreamingCoordinator.h`: `strata_disk.fdg`
- `engine/render/StrataIndexResidency.h`: `strata_memory.fdg`, `strata_room.fdg`
- `engine/render/StrataIndexResidency.cpp`: `strata_memory.fdg`, `strata_room.fdg`
- `engine/render/StrataPortableRender.h`: `strata_drawn.fdg`, `strata_views.fdg`, `strata_leaves.fdg`
- `engine/render/StrataPortableRender.cpp`: `strata_drawn.fdg`, `strata_views.fdg`, `strata_leaves.fdg`
- `engine/render/StrataStreamingCoordinator.cpp`: `strata_memory.fdg`, `strata_disk.fdg`
- `engine/render/StrataGeometry.h`: `strata_tree.fdg`
- `engine/render/StrataView.h`: `strata_view.fdg`, `strata_tree.fdg`
- `engine/render/StrataView.cpp`: `strata_view.fdg`, `strata_tree.fdg`
- `engine/render/StrataDebugView.h`: `strata_view.fdg`
- `engine/render/StrataDebugView.cpp`: `strata_view.fdg`
- `engine/render/StrataGpuScene.h`: `strata_source.fdg`
- `engine/render/StrataGpuScene.cpp`: `strata_source.fdg`
- `engine/render/StrataRenderRouting.h`: `strata_source.fdg`
- `engine/render/StrataRenderRouting.cpp`: `strata_source.fdg`
- `engine/render/StrataRendererPreview.h`: `strata_source.fdg`
- `engine/render/StrataRendererPreview.cpp`: `strata_source.fdg`
- `engine/render/StrataVulkanIndirectContract.h`: `strata_source.fdg`
- `engine/render/StrataVulkanIndirectContract.cpp`: `strata_source.fdg`
- `engine/render/StrataGpuCulling.h`: `strata_chooser.fdg`, `strata_cull.fdg`, `strata_mask.fdg`, `strata_scene_tree.fdg`
- `engine/render/StrataGpuCulling.cpp`: `strata_chooser.fdg`, `strata_cull.fdg`, `strata_mask.fdg`, `strata_scene_tree.fdg`
- `engine/render/StrataSpatialSnapshot.h`: `strata_scene_tree.fdg`, `strata_source.fdg`
- `engine/render/StrataSpatialSnapshotGpu.h`: `strata_scene_tree.fdg`
- `engine/render/StrataSpatialPrefilter.h`: `strata_chooser.fdg`
- `engine/render/StrataSpatialParity.h`: `strata_chooser.fdg`
- `engine/render/StrataSpatialIndirectProbe.h`: `strata_chooser.fdg`
- `engine/render/StrataSpatialBatchMask.h`: `strata_chooser.fdg`
- `engine/render/StrataSpatialRouteTiming.h`: `strata_trials.fdg`
- `engine/render/StrataSpatialAdaptive.h`: `strata_trials.fdg`
- `engine/render/StrataSpatialBatchCalibration.h`: `strata_trials.fdg`
- `engine/render/StrataMetalIcbArguments.h`: `strata_icb.fdg`
- `engine/render/StrataMetalIcbProbe.h`: `strata_icb.fdg`
- `engine/render/StrataGpuCasterFrontier.h`: `strata_casters.fdg`
- `engine/render/Renderer3DSurfaces.h`: `surface_targets.fdg`, `moved_things.fdg`
- `engine/render/Renderer3DSurfaces.cpp`: `surface_targets.fdg`, `moved_things.fdg`
- `engine/render/Renderer3DRipples.cpp`: `mesh_draw.fdg`, `water_rings.fdg`, `water_programs.fdg`
- `engine/render/Renderer3DTransparent.cpp`: `water_draws.fdg`
- `engine/render/Renderer3DWater.h`: `water_rings.fdg`, `water_programs.fdg`, `water_draws.fdg`
- `engine/render/NereidRippleAtlas.h`: `ripple_plan.fdg`, `water_rings.fdg`
- `engine/render/NereidRippleGpuSelection.h`: `mesh_draw.fdg`, `water_rings.fdg`
- `engine/render/NereidRippleGpuCull.h`: `water_rings.fdg`
- `engine/render/NereidRippleFeedback.h`: `ripple_plan.fdg`, `water_rings.fdg`
- `engine/render/NereidRippleScheduler.h`: `ripple_plan.fdg`
- `engine/render/NereidFlowBinding.h`: `mesh_draw.fdg`
- `engine/render/NereidRangeBatch.h`: `mesh_draw.fdg`, `water_looks.fdg`
- `engine/render/NereidRangeBounds.h`: `water_looks.fdg`
- `engine/render/GlobalGeometryPool.h`: `geometry_pool.fdg`
- `engine/render/GlobalGeometryPool.cpp`: `geometry_pool.fdg`
- `engine/render/GeometryPoolEligibility.h`: `geometry_pool.fdg`
- `engine/bake/CapturedBake.cpp`: `bake_scene.fdg`
- `engine/bake/StaticSurface.h`: `bake_scene.fdg`
- `engine/render/LightmapUv.h`: `light_places.fdg`
- `engine/render/LightmapUv.cpp`: `light_places.fdg`
- `engine/nav/NavMesh.h`: `game/nav_mesh.fdg` (sums of `game/nav_trials.fdg`)
- `engine/nav/OffMeshLinks.h`: `game/off_mesh_links.fdg` (as before; saving a `LinkTraversal` goes with the archive of `engine/mechanics`)
- `engine/nav/GpuOrca.h`: `game/orca_gpu_batch.fdg`
- `engine/nav/OrcaGpuBatch.h`: `game/orca_gpu_batch.fdg` (`run`, `submit`; the host asks `arrive` once a frame instead of a callback)
- `engine/compute/ComputeTwinCatalog.h`: `compute_twins.fdg` (`tools/compute/check_twin_catalog.py` compares the rows)
- `engine/compute/ComputeProfile.h`: `compute_profile.fdg`
- `engine/compute/ComputePolicy.h`: `compute_choice.fdg`, `compute_policy.fdg`
- `engine/compute/ComputeRuntime.h`: `compute_choice.fdg`
- `engine/roads/RoadView.cpp`: `road_view.fdg` (the host gives and takes models, sheets and pictures; `gpu_owned.fdg` counts what `owned` names)
- `engine/roads/RoadView.h`: `road_view.fdg`
- `engine/roads/RoadBridgeAdapter.h`: `road_bridge.fdg`
- `engine/roads/RoadModel.cpp`: `road_model.fdg` (`built`), `road_kinds.fdg`
- `engine/roads/RoadModel.h`: `road_model.fdg`
- `engine/roads/RoadKit.cpp`: `road_paint.fdg`, `road_view.fdg`
- `engine/roads/RoadKit.h`: `road_paint.fdg`
- `engine/roads/RoadNet.cpp`: `road_net.fdg`, `road_lines.fdg`, `road_decks.fdg`
- `engine/roads/RoadNet.h`: `road_net.fdg`, `road_data.fdg` (`Found`), `road_types.fdg`
- `engine/roads/RoadNetworkData.cpp`: `road_data.fdg`; telling a listener which keys are read ends with the C++ documents
- `engine/roads/RoadRows.h`: nothing, it is only for calls
- `engine/roads/RoadTypes.cpp`: `road_types.fdg`, `road_kinds.fdg`
- `engine/render/SunShadowSurfaceSource.h`: `sun_solids.fdg`
- `engine/render/SunShadowRigidPose.h`: `sun_solids.fdg`
- `engine/spatial/BoxIndex.h`: `box_search.fdg`
- `engine/spatial/IntegerCellRange.h`: `grid_walks.fdg`
- `engine/spatial/OrderedCellMap.h`: `grid_walks.fdg`
- `engine/spatial/BudgetedPointBuckets.h`: `cell_stores.fdg`
- `engine/spatial/SpatialPredicates.h`: `plane_tests.fdg`
- `engine/spatial/BoundedRanking.h`: `game/bounded_ranking.fdg`
- `engine/spatial/DenseBuckets.h`: `game/dense_buckets.fdg`
- `engine/spatial/DenseCellLists.h`: `game/dense_cell_lists.fdg`
- `engine/spatial/CubeSphere.h`: `cube_sphere.fdg` and `game/cube_sphere.fdg`
- `engine/spatial/CubeSphere.cpp`: `cube_sphere.fdg`
- `engine/spatial/SphereTopology.h`: `sphere_topology.fdg`, `geodesic.fdg` and `cube_sphere.fdg`
- `engine/spatial/Surface.h`: `game/surface.fdg`
- `engine/spatial/GpuComputeKernel.h`: `box_gpu.fdg`
- `engine/spatial/FloatVector.h`: `vec3` and `vec4` of the language
- `engine/spatial/AffineWorldBounds.h`: `box_tests.fdg`
- `engine/spatial/LegacyClipEnvelope.h`: `box_tests.fdg`
- `engine/spatial/SpatialSimd.h`: `box_tests.fdg`
- `engine/spatial/GpuQueryTypes.h`: `box_tests.fdg`
- `engine/spatial/GpuQuery.h`: `box_gpu.fdg`
- `engine/spatial/GpuGridQuery.h`: `box_gpu.fdg`
- `engine/spatial/GpuGridTypes.h`: `box_trees.fdg`
- `engine/spatial/GpuWideBvhTypes.h`: `box_trees.fdg`
- `engine/spatial/GpuQuantizedBvhTypes.h`: `box_trees.fdg`
- `engine/spatial/GpuMortonBvhTypes.h`: `box_trees.fdg`
- `engine/spatial/GpuMortonMaintenanceTypes.h`: `box_trees.fdg`
- `engine/spatial/GpuCandidateMaskTypes.h`: `box_trees.fdg`
- `engine/spatial/GpuWideBvhQuery.h`: `box_gpu.fdg`
- `engine/spatial/GpuCandidateMask.h`: `box_gpu.fdg`
- `engine/spatial/GpuMortonBvhBuild.h`: `box_gpu.fdg`
- `engine/spatial/GpuMortonMaintenance.h`: `box_gpu.fdg`
- `engine/spatial/GpuRayQuery.h`: `box_gpu.fdg`
- `engine/spatial/GpuCubeSphere.h`: `box_gpu.fdg`
- `engine/spatial/GpuGeodesicSphere.h`: `box_gpu.fdg`, `geodesic.fdg`
- `engine/spatial/GpuNeighborGrid.h`: `near_points.fdg`
- `engine/spatial/GpuRadixSort.h`: `gpu_sort.fdg`
- `engine/spatial/JumpFlood.h`: `jump_flood.fdg`
- `engine/spatial/GpuJumpFlood.h`: `jump_flood.fdg`
- `engine/spatial/SpatialPerformanceRouter.h`: `route_costs.fdg`
- `engine/spatial/MortonMeasuredRoute.h`: `route_costs.fdg`
- `engine/spatial/MortonBatchWorkload.h`: `route_costs.fdg`
- `engine/spatial/MortonBatchTrialBudget.h`: `morton_routes.fdg`
- `engine/spatial/MortonSnapshotDelta.h`: `morton_routes.fdg`
- `engine/spatial/MortonSnapshotPolicy.h`: `morton_routes.fdg`
- `engine/pulse/Recorder.h`: `flight.fdg`
- `engine/pulse/Observations.h`: `flight.fdg`
- `engine/pulse/SourceScopes.h`: `flight.fdg`
- `engine/pulse/Identity.h`: `flight.fdg`
- `engine/pulse/PlatformTiming.h`: `flight.fdg`
- `engine/livepatch/LivePatchSession.h`: `live_session.fdg`
- `engine/livepatch/LocalProposal.h`: `live_session.fdg`
- `engine/livepatch/StudioObjectAuthority.h`: `live_session.fdg`
- `engine/livepatch/PausedFrame.h`: `live_session.fdg`
- `engine/livepatch/MaterialPatch.h`: `live_looks.fdg`
- `engine/livepatch/LookPatch.h`: `live_looks.fdg`
- `engine/livepatch/ShaderGraphPatch.h`: `live_looks.fdg`
- `engine/livepatch/TextureGraphPatch.h`: `live_looks.fdg`
- `engine/livepatch/ImportedTexturePatch.h`: `live_looks.fdg`
- `engine/livepatch/TextureAuto.h`: `live_looks.fdg`
- `engine/livepatch/Relaunch.h`: `relaunch.fdg`, `game/match_relaunch.fdg` for bundle, trace and report APIs.
- `engine/livepatch/Relaunch.cpp`: `game/match_relaunch.fdg` for snapshot guards, reversible preview, restore checks and ordered comparison on the match.
- `engine/livepatch/NativeParity.h`: `game/match_relaunch.fdg` for native scalar probes resolved by module ID.
- `engine/livepatch/LogicPatch.h`: `game/live_patch.fdg`, `game/match_setup.fdg`, `game/match_run.fdg` for paused owner checks, rules tuning, publication, rollback and target metadata.
- `engine/livepatch/ObjectPatch.h`: `game/live_patch.fdg`, `object_patch.fdg`, `game/persistent_ecs.fdg` for entity addresses, typed edits, reversible publication and field and slot inspection.
- `engine/livepatch/AssetPatch.h`: `live_files.fdg`
- `engine/livepatch/SoundGenPatch.h`: `live_files.fdg`
- `engine/livepatch/UiPatch.h`: `live_files.fdg`
- `engine/livepatch/EffectPatch.h`: `live_effects.fdg`
- `engine/livepatch/EntityEffectsPatch.h`: `live_effects.fdg`
- `engine/livepatch/PrismaPatch.h`: `live_effects.fdg`
- `engine/livepatch/TerrainPatch.h`: `live_ground.fdg`
- `engine/livepatch/TypesPatch.h`: `live_ground.fdg`
- `engine/livepatch/LivePatchSettingsAdapter.h`: `live_ground.fdg`
- `engine/atlas/AtlasFormat.h`: `atlas_pages.fdg`, `texture_library.fdg`
- `engine/atlas/AtlasFormat.cpp`: `atlas_pages.fdg`, `texture_library.fdg`
- `engine/atlas/ImageDecode.cpp`: `texture_library.fdg`
- `engine/atlas/TextureLibrary.h`: `texture_library.fdg`
- `engine/atlas/TextureLibrary.cpp`: `texture_library.fdg`
- `engine/mods/Mods.h`: `mods.fdg`
- `engine/mods/Mods.cpp`: `mods.fdg`
- `engine/markup/MarkupAlphaStats.h`: `markup_shapes.fdg`
- `engine/markup/MarkupClip.h`: `markup_clip.fdg`
- `engine/markup/MarkupEdits.h`: `markup_edits.fdg`
- `engine/markup/MarkupFrameKey.h`: `markup_shapes.fdg`
- `engine/markup/MarkupImage.h`: `markup_picture.fdg`
- `engine/markup/MarkupOpaqueCapture.h`: `markup_reads.fdg`
- `engine/markup/MarkupPauseGate.h`: `markup_changes.fdg`
- `engine/markup/MarkupPerf.h`: `markup_facts.fdg`, `markup_clip.fdg`
- `engine/markup/MarkupPixelIdentity.h`: `markup_shapes.fdg`
- `engine/markup/MarkupPixelPicking.h`: `markup_shapes.fdg`
- `engine/markup/MarkupPixelReadback.h`: `markup_reads.fdg`
- `engine/markup/MarkupPostExecution.h`: `markup_facts.fdg`
- `engine/markup/MarkupReactiveCoverage.h`: `markup_reads.fdg`
- `engine/markup/MarkupReactiveReadback.h`: `markup_reads.fdg`
- `engine/markup/MarkupRedact.h`: `markup_board.fdg`
- `engine/markup/MarkupSession.h`: `markup_board.fdg`
- `engine/markup/MarkupUiAlphaReadback.h`: `markup_reads.fdg`
- `engine/markup/MarkupUiCoverage.h`: `markup_facts.fdg`
- `engine/markup/MarkupWindow.h`: `markup_window.fdg`, `markup_paint.fdg`

## Slower than the C++ was

To speed up when all has moved. Times are C++ / Fledge.

- Worlds of a few solids, batches of boxes, copies of worlds and loops right after a change: the table above. `world::intersect` 63 / 95 ns.
- MessagePack: writing 0.84 / 1.13 us for a small message, 1930 / 2575 us for a large one. Reading is faster.
- zstd: unpacking 6 MB 4.2 ms with the C library and its assembly / 8.8 ms (6.5 ms with the C that was in the engine); packing takes 2 to 3 times as
  long at the same size, only when packs are built.
- Pictures of letters: 2.5 / 3.4 us at 12 pixels, 26 / 30.9 us at 200, once for each letter.
- Painting 64 cells of a map with 40,000 painted cells 26 / 67 us: the sorted lists of cells and words are written again at each edit, the C++ had a tree.
- Boxes, 65,536 at once: which are seen 0.16 / 1.8 ms (the C++ had AVX2 by hand), asked one by one 0.8 / 3.8 ms, a tree in the order of the curve 1.1 / 11.4 ms, 94 boxes of it
  mended 0.02 / 0.17 ms, small nodes made 1.9 / 4.4 ms and asked 0.75 / 1.6 ms.
- Boxes of whole numbers asked from C++ (`BoxIndex`), 20 / 256 / 4000 boxes: a point 26 / 74 / 304 ns before, 256 / 309 / 678 ns now; 20 boxes built 4.4 / 43 us; a box moved
  111 / 237 / 105 ns before, 286 / 712 / 3435 ns now. Most of it is the way across, which goes with the callers. A segment 405 / 2086 / 15476 before, 493 / 1476 / 8905 ns now.
- Editing together: a document crosses as text and is read again after each change of it.
- Navigation mesh in a match: each question for a path writes the lists of rectangles and ways of the whole mesh anew (`_search` of `game/nav_mesh.fdg`); not measured.
- STRATA: one choice of clusters with all calls of a test device 13 / 16 us (gcc -O1 on both sides, with the cost of the test itself).

## Quaternion reference checks

Reproduce the 20,000 quaternion inputs with FixedQuaternion.h in both
numeric modes before comparing platform math libraries. Keep the fixed
checksum universal and compare float on the same host as its reference.

### Gathering practices

Use culture.fdg for the shared depot practices and individual slot
preferences of Community.h. Keep BehaviorCultureEcs.h v1 fields in the
match registry. Check successful and empty trips, rejected receipts,
persistence and the two levels of slot utility.

### Depot offices

Use mind_groups for the three offices in Community.h. Observe worker loss
before the shared budget is distributed. Check leadership, appointment,
delegation expiry and the second election after a leader leaves.

### Gathering contacts

Register SocietyEcs.h v1 components in the match and route verified depot
topics through society.advance. Check one-hop disclosure, failed updates,
duplicate steps, stale entity references and persistence.

### Experience of route followers and gatherers

Share the existing episodic memory and personality schemas between the two
projects. Check that the same receipt cannot affect memory or mood twice.

### Gather Lab community

Wire the shared budget, offices, story, knowledge and trials to the actual
depot and its three gatherers. Test the enabled community through the
project installer, including trip outcomes and the election.

Connect optional dialogue and strategy requests to one speaker and one
bridge. Test individual switches, budget admission, expiry and restore.

### Local Gather Lab host

Reuse the match setup and project module installer for a local session.
Validate the physical speaker, listener and depot before exporting scoped
observations or admitting a recorded command for the next tick.

### Mechanics workshop map fields

Read the three tables in native schema order, accept only bounded integer
fields, and resolve all references to placed entities before installation.
Compare all eleven component types and the supplied workshop map.

### Workshop command admission

Keep tick and sequence through script validation. Authenticate the seat,
source and declared argument, then record the seat cursor only on success.
Check duplicate rejection, rollback, command costs and the nine-byte schema.

### Workshop match setup

Pass the resolved map and the placed entities together to project setup.
Install time, physics and rules in order, then register actions only for
groups selected by the command list. Check the original map and saves.

### Training range rules

Switch eligible oaks using the existing ownership query and unit transform.
Check the actual map, both commands, owner filtering and archived type IDs.

### Native sample registration

Route courtyard, encounter and fogtour through shared match setup. Verify the training range against the native sample digest.

### World Processes map preflight

Validate authored components, ECS references and suite flags before registration. Cover disabled links, dead targets and budgets.

### World Processes in standalone matches

Install ECHO, FRACTURE and AETHER from resolved map placements. Compare the native combined fixture and opt-out saves.

### GRANULAR fields

Reuse granular.ready and settle in flat matches. Verify atomic source changes, mass, obstacles, saved grids and rollback.

### Extended World Processes suite

Check ordering, empty opt-ins, disabled references and saved matches for MORPH, CIRCUIT, GRANULAR and SOCIETY.

### External loads on process fields

Resolve host loads, transport bias and fall direction only on fresh ticks. Reject unresolved samples before publishing any field.

### All ten flat process groups

Exercise the map installer with every default authoring form. Verify system order, flags and continuation through the native save layout.

### Sample PHYSIS in the match

Use the authoritative field list and the baseline on maps without PHYSIS. Exercise owner-relative loads on MORPH nodes.

### Authored process examples

Run the 29 example entities in a single match with stratification, loaded nodes and archive recovery.

### World Processes on a planet and moon

Select Surface CROWD, IMPRINT, EVOLVE and gravity support. Run the existing map with generic and demo installers.

### Spherical shore contact

Project canonical sea flow into the local shore frame. Test terrain edits, priority and isolation of water on different planets.

### Scheduled banks on planets

Validate cadence, terrain, water ownership and authored foundations against map placements before creating schemas.

### Bank cadence and rollback

Run scheduled erosion, reconcile foundations and ground units, then transport sediment. Reject a batch without leaving partial changes.

### Bank erosion under planted trees

Share the root delivery resource with the forest installer. Require complete
bindings before erosion and roll back support changes and fall receipts
when a later edit or transport rejects the batch.

### Climate at planted sites

Map explicit PHYSIS cells to the current planetary surface, then apply
local wetness, EVOLVE region limits and conserved sea inundation in order.
Check live terrain, stale weather and body isolation on the planetary demo.

### Planet forest schedule

Install shared roots, mapped weather, growth, decay and nutrients in order.
Publish each due batch atomically. Check woody and grass plants through
the ordinary project installer with replay and save continuation.

### Forest fall receipts in ordinary matches

Keep the durable capsule ledger in the same commit as the forest update.
Verify a fallen tree, restore, single delivery and rejection of physics on
a peer without the single-authority host.

### Dedicated server lifecycle

Configure extensions before creating the server, update control leases
before simulation, then update extensions. Test the order, startup errors,
stats cadence and shutdown with in-memory transports.

## Budgeted path requests for a live match

Finish MapGrid request and service entry points on top of begin_path
and step_path. Preserve the Q16 endpoints, aging, queue order, work
accounting, soft cells, active restarts and versioned LRU from
engine/nav/PathRequestQueue.h. Compare against a direct path at
completion and against native queue traces. Keep the runtime cache
outside persistence and the C++ word layout.

Measure repeated requests separately from empty-cache runs. Retain the
A* frontier between service ticks and pack it only for snapshots. Validate
a restored in-flight job and the cache eviction and invalidation cases.

### Spherical navigation tables

Compare cube and geodesic cells against the original spatial API, including
Q16 centres, seam neighbours, chords, Q32 areas and rotation at antipodes.
Reuse the existing geodesic and cube math. See [topology checks](../agent-handoffs/fledge-core-sphere-topology.md).

### Compiler and Box3D package

Raise every generated library together. Refresh all direct git dependency
locks from a clean home, including box3d in the engine, check locked fetch,
regenerate all targets and run module tests before switching physics callers.
