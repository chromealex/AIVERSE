# Файлы движка, которые подключают только их тесты

Список от 28.12.2026. Владелец ответил на него: «Ничего не удалять». Всё это переходит на Fledge вместе с версиями для видеокарты; многое уже перенесено.

Число перед именем: строки без пустых. Пояснения взяты из самих файлов.

## Нет ни в документации, ни в навыках: 193 файлов, 10511 строк


### apps/editor

- 45 `EditorSelection.h` What the Inspector shows. Hierarchy/Project/Scene set it.

### engine/buildings

- 224 `BuildingDestructionAdapter.h` CPU-only bridge from functional buildings to the existing deterministic structure-destruction library. Coordinates are building-local. The w
- 230 `BuildingDestructionWorldOwner.h` Explicit world-owner adapter for static orthogonal destructible buildings. Call on the existing fixed-tick/physics structural barrier. The c
- 149 `BuildingFurnitureEcs.h` Opt-in, authoritative furniture occupancy adapter. No animation, inventory, teleport or additional actor store. Game command handlers call t
- 110 `BuildingInstanceRenderer.h` Render-owner-thread bridge. Uses the existing model cache, retirement queue and Renderer3D instancing. No secondary GPU resource owner. Call
- 61 `BuildingStreamRenderer.h` On the existing render owner thread, before submission. Preserve the last successful selection on failure. The frame scope must survive rend

### engine/character/vivid

- 89 `MorphLodTransfer.h` VIVID explicit source-to-LOD sparse morph transfer. Authoring is conservative: a stable source-vertex map is mandatory.

### engine/cloth

- 6 `Xpbd.h` 

### engine/fx

- 125 `SpectraFxEmitterAsset.h` SpectraFX emitter program asset codec v1. Strict JSON and atomic parse. Effect names resolve lazily through the existing ParticleSystem load
- 92 `SpectraFxEmitterController.h` SpectraFX tracked emitter controller. Emits presentation callbacks as an effect starts and when its emission ends. Does not claim particle e
- 139 `SpectraFxEmitterRuntime.h` SpectraFX lifecycle: authored emitter stages and CPU runtime adapter. The existing ParticleSystem retains ownership of particle simulation,
- 73 `SpectraFxEventMap.h` SpectraFX mapping for the engine's actual SimEvent presentation stream. This is an optional game-owned adapter, not a new gameplay authority
- 187 `SpectraFxGraph.h` SpectraFX graph v2: bounded presentation-cue DAG with typed parameters. Executes on the host's presentation thread, never during authoritati
- 235 `SpectraFxGraphAsset.h` SpectraFX graph asset v1. Strict, versioned JSON authoring interchange. JSON is presentation data and cannot modify deterministic game state
- 95 `SpectraFxGraphAuthoring.h` SpectraFX authoring model: topology edits for a future node editor. Every operation validates a complete temporary graph before committing.
- 47 `SpectraFxGraphCollector.h` SpectraFX: opt-in read-only Simulation event collector -> canonical graph playback. Use this after the gameplay module registered its system
- 114 `SpectraFxGraphPlayback.h` SpectraFX: route generic ECS presentation cues to canonical particle graphs. The existing SpectraGraphAssets compiles Spawn/Initialize/Updat
- 119 `SpectraFxGraphRegistry.h` SpectraFX graph routing and per-instance parameter overrides. Presentation only; authored graph contents can be replaced in a live editor. N

### engine/physis

- 78 `PhysisFieldCommandHost.h` PHYSIS Stage 27: optional authoritative Simulation bridge. Install during GameModule::setup after installTrackedFromMap, before setup seals.
- 93 `PhysisFieldCommands.h` PHYSIS Stage 25: host-owned, deterministic tick-boundary field command queue. No editor, game, network, or renderer dependencies. Queue is t
- 51 `PhysisFieldJournal.h` PHYSIS Stage 26: immutable authoritative command history and replay cursor. Host must restore World snapshot BEFORE reconstructing a queue f

### engine/render

- 43 `GiAttention.h` Attention weight for the GI probe scheduler. Presentation only: no ECS, no GPU. Sources, strongest first with a top-down cursor: the cursor,
- 54 `GiDynamicSampling.h` CPU reference matching the four-probe tetrahedral interpolation in GiDynamicShaders.h. Used by tests and optional software validation, never
- 49 `GiLightingComposition.h` Shared compositing contract for independent GI layers (CPU reference; shaders must mirror it). A scene MUST designate exactly one static ind
- 165 `LumaCpuAlphaDrawCapture.h` Explicit CPU reference capture of actual retained ModelDraw packets. No access to raw BVH geometry: only the alpha-aware snapshot is exposed
- 49 `LumaRtDeformCasterSource.h` Synchronous capture of selected ModelDraw owners before view culling. Call only for the disjoint dedicated draw owners certified by the host
- 25 `LumaWeaveDdgiClassification.h` Unknown coverage never proves that a probe is inside geometry. Inactive is reserved for explicitly excluded probes, not unsigned SDF hits.
- 26 `LumaWeaveDdgiEvidence.h` 
- 34 `LumaWeaveDdgiGBufferQueries.h` 
- 38 `LumaWeaveDdgiHitProvider.h` Callable provider for runDdgiUpdate; borrowed resources must share device and lifetime.
- 29 `LumaWeaveDdgiIndexedCandidates.h` 
- 71 `LumaWeaveDdgiLightGrid.h` Logical budget includes cell keys and index entries, not allocator overhead.
- 64 `LumaWeaveDdgiLightGridGpu.h` Indexed shortening requires caller certification of coordinate validity AND conservative CPU/GPU cell boundary parity for every surface in t
- 51 `LumaWeaveDdgiLightingResources.h` Conservative charge of full scratch capacity, independent of actual tile occupancy.
- 53 `LumaWeaveDdgiLightingRuntime.h` One bounded tile per call. Caller owns stable input snapshots and ordered GPU resources.
- 29 `LumaWeaveDdgiRayDispatch.h` 
- 24 `LumaWeaveDdgiReceiverMaterials.h` 
- 40 `LumaWeaveDdgiRelocation.h` Sample callback returns optional unsigned clearance in grid-local units. This policy improves clearance, but cannot classify inside/outside.
- 55 `LumaWeaveDdgiSurfelChunks.h` frameRevision changes whenever world-to-grid transform changes. material/lighting revisions must cover all callback input changes.
- 45 `LumaWeaveDdgiSurfelProducer.h` Transform maps world-space geometry into the same local grid as SDF. Lighting callback supplies linear diffuse albedo, direct irradiance and
- 20 `LumaWeaveDdgiTracePass.h` Both buffers are borrowed, must survive submission and have actual capacities. A false result invalidates the batch; no CPU readback is need
- 48 `LumaWeaveDdgiUpdatePass.h` Provider encodes per-ray surface lighting after trace; false prevents publication.
- 211 `LumaWeaveDirectReference.h` LumaWeave CPU correctness reference for importance-sampled DIRECT lighting. This is NOT a spatial/temporal ReSTIR reservoir or GPU lighting
- 26 `LumaWeaveHybridAtrous.h` Fixed temporal moments guide all iterations. Host extracts history values into separate buffer, ping-pongs values with steps 1,2,4,... and o
- 25 `LumaWeaveHybridAttributionBvh.h` Candidate only: status.x=1, status.y=packed triangle index. Zero is unknown, including exhausted traversal. Host certifies bounds, topology,
- 24 `LumaWeaveHybridContactRays.h` Local lights include spots after host cone/range culling. Invalid rays are unknown, not visible. Host supplies regional coordinates and bias
- 34 `LumaWeaveHybridDenoiseFrame.h` Host supplies extraction, actual barriers, history lease submission and aligned guides. Discard partial output on failure. Full precision hi
- 27 `LumaWeaveHybridDenoiseUpsample.h` Guides must represent corresponding pixel centers and same identity space. Zero confidence means no reconstruction; composition must preserv
- 30 `LumaWeaveHybridDiffuseTransport.h` Inputs are irradiance (not directional radiance), linear HDR and previous immutable bounce snapshot. Host must supply certified surface/mate
- 47 `LumaWeaveHybridDirectionalDispatch.h` 
- 18 `LumaWeaveHybridDirectionalRadiance.h` One invocation owns one probe. Updates are pre-binned into disjoint contiguous ranges by host; no atomic float accumulation required. Six co
- 18 `LumaWeaveHybridDirectionalSample.h` Host supplies spatial weights and independently established visibility. Finest valid cascade wins. Zero alpha denotes unavailable radiance.
- 44 `LumaWeaveHybridFallbackDispatch.h` Caller owns actual capacities and fences, including failed partial work.
- 30 `LumaWeaveHybridFallbackPass.h` Borrowed resources and pipelines must survive the current GPU submission. The caller owns ray export and must invalidate outputs on any fail
- 12 `LumaWeaveHybridFallbackQueue.h` Counter must be reset to zero in ordered GPU work before dispatch. Queue records: origin, direction, source index (uint4).
- 31 `LumaWeaveHybridGiFrame.h` Host supplies independently resolved radiance and matching ray ranges. Destination probe storage is inactive and initialized/retained before
- 69 `LumaWeaveHybridHistoryRegistry.h` 
- 35 `LumaWeaveHybridHitResolveDispatch.h` Caller owns all actual capacities and GPU lifetime. Failure invalidates dense.
- 24 `LumaWeaveHybridIrradiance.h` Six-axis cosine-weighted approximation, exact for constant radiance only (below clamp). Not an unbiased hemisphere integral. Host supplies s
- 30 `LumaWeaveHybridOcclusionComposite.h` Per-light direct contribution only; never multiply the whole HDR scene. min shadow fusion is a heuristic, not joint visibility integration.
- 30 `LumaWeaveHybridOcclusionFrame.h` Trace callback supplies actual hybrid evidence and contact ranges (offset=i*contactSamples,count=contactSamples). Host owns ordering, resour
- 32 `LumaWeaveHybridPbrEvaluate.h` Linear base/emission samples, ORM=occlusion/roughness/metallic. Host certifies texture availability, tangent frame and surface identity. Alp
- 55 `LumaWeaveHybridProbeClipmap.h` 
- 26 `LumaWeaveHybridProbeFeedback.h` Host supplies matching identities and contiguous per-probe ranges. Cache-only fallback is rejected to avoid uncontrolled energy feedback.
- 66 `LumaWeaveHybridProbeOwner.h` 
- 47 `LumaWeaveHybridProbeRays.h` 
- 28 `LumaWeaveHybridProbeRetention.h` Remap emitted by clipmap is strictly ordered by destination.
- 43 `LumaWeaveHybridProbeSchedule.h` 
- 42 `LumaWeaveHybridRadianceCache.h` Isotropic radiance reference cache. Host maps regional positions to probes,
- 44 `LumaWeaveHybridRadianceContract.h` Premultiplied confidence, receiver BRDF applied later by composite.
- 46 `LumaWeaveHybridRayBudget.h` 
- 28 `LumaWeaveHybridReflectionComposite.h` ExistingSpecular must be the exact replaceable indirect specular term already included in scene, not direct specular. All values share linea
- 34 `LumaWeaveHybridReflectionFrame.h` TraceAndPack must encode tracing, visibility resolution and packing of matching receiver/sample/incident-radiance records. Unknown visibilit
- 33 `LumaWeaveHybridReflectionPack.h` Host supplies matching SDF hits and incident screen/cache/environment radiance, receiver material values, real barriers and resource leases.
- 29 `LumaWeaveHybridReflectionRays.h` Rejected samples have zero PDF and invalid ray. Host supplies regional receivers and random samples, orders dispatches and preserves zero co
- 25 `LumaWeaveHybridReflectionResolve.h` Linear HDR Monte Carlo contribution, not final composited color. Clamp introduces bias; zero-PDF samples contribute zero, not resampling.
- 62 `LumaWeaveHybridSdfArena.h` 
- 47 `LumaWeaveHybridSdfAsyncRuntime.h` 
- 38 `LumaWeaveHybridSdfBootstrap.h` Confirm returns optional descriptor packet from completed GPU metadata. No descriptor publication while generation is still in flight.
- 41 `LumaWeaveHybridSdfCavernProvider.h` Ordered edits are a left-fold CSG program, not an unordered spatial set. Host supplies immutable complete snapshot in the same frame as base
- 61 `LumaWeaveHybridSdfCertificateCache.h` Content digests supplied by trusted cook pipeline; include geometry, coordinate frame, transform, numeric policy and certification algorithm
- 43 `LumaWeaveHybridSdfCertificateStore.h` Single writer per directory, trusted local cook output. Rename provides atomic visibility where supported; no power-loss durability guarante
- 63 `LumaWeaveHybridSdfClipDescriptors.h` Revision(key) and Owns(key,slot,generation) must consult independent authoritative immutable residency state. Stale pages become invalid.
- 51 `LumaWeaveHybridSdfClipDoubleUpload.h` Atlas identity must refer to an immutable matching atlas snapshot. Even failed upload attempts must be finished with a submission fence.
- 69 `LumaWeaveHybridSdfClipUpload.h` 
- 42 `LumaWeaveHybridSdfClusterChanges.h` 
- 33 `LumaWeaveHybridSdfClusterCut.h` Trusted hierarchy: roots cover the region, children partition parent coverage. Reject repeated nodes/cycles rather than silently dropping th
- 34 `LumaWeaveHybridSdfClusterProvider.h` Input must be a complete, nonoverlapping hierarchy cut covering all relevant geometry. Missing clusters cannot be treated as empty.
- 27 `LumaWeaveHybridSdfComposeIntervals.h` Mesh input is unsigned nearest distance, terrain input is interval. Missing coverage in either source is unknown, never empty.
- 39 `LumaWeaveHybridSdfCook.h` Inputs are immutable surfaces in the final certified coordinate frame. Offline/worker only. buildBudget is per tree, not peak process memory
- 47 `LumaWeaveHybridSdfCsg.h` 
- 35 `LumaWeaveHybridSdfCsgController.h` 
- 39 `LumaWeaveHybridSdfCsgCull.h` Filter only union/subtraction edits proven neutral after symmetric truncation. Clamp commutes with min/max and negation. Intersections must
- 119 `LumaWeaveHybridSdfCsgIndex.h` SPATIUM median-split hierarchy: <=8 entries per leaf, longest-axis split on the entry bounds minimum (nth_element).
- 50 `LumaWeaveHybridSdfCsgPacking.h` 
- 61 `LumaWeaveHybridSdfCsgUpload.h` 
- 51 `LumaWeaveHybridSdfCubeSphere.h` Extended face UV maps across seams using the same canonical tie rule.
- 45 `LumaWeaveHybridSdfDirty.h` Finite influence is valid ONLY for a distance field clamped to that radius. Unbounded nearest-surface fields require global invalidation.
- 57 `LumaWeaveHybridSdfDoubleArena.h` Explicit submission protocol. One writer, one active reader snapshot. Host rebuilds or copies retained pages into the inactive arena.
- 54 `LumaWeaveHybridSdfEcsSnapshot.h` Full immutable snapshot from completed authoritative ECS tick.
- 39 `LumaWeaveHybridSdfExcavation.h` Local bounds are safe for truncated fields with host-supplied influence radius and unchanged ordering. Intersection/order changes invalidate
- 28 `LumaWeaveHybridSdfExport.h` 
- 33 `LumaWeaveHybridSdfFingerprint.h` Digest implements update(const uint8_t*,size_t) and finish() returning array<uint8_t,32>. Use a trusted SHA-256 implementation in the cook o
- 54 `LumaWeaveHybridSdfGenerate.h` Unsigned surface distance is deliberately used for mixed/open geometry. BVH must contain every relevant surface, not merely triangles inside
- 42 `LumaWeaveHybridSdfGeometryChanges.h` Acknowledge only after every consumer has processed this revision.
- 42 `LumaWeaveHybridSdfGeometryRegistry.h` 
- 33 `LumaWeaveHybridSdfGpuCsg.h` a.w radius, b.w certified error; mode.x primitive, mode.y operation. Base and output intervals use lo>hi as unknown sentinel.
- 13 `LumaWeaveHybridSdfGpuHeightfield.h` Host validates buffer lengths, finite FP32 inputs, slope/error bounds, regional coverage and dispatch dimensions. Output is interval, not ex
- 12 `LumaWeaveHybridSdfGpuPlanet.h` Six contiguous square faces in SdfCubeFace order, radial offsets in metres. Host certifies full coverage, interpolation error, and FP32 radi
- 63 `LumaWeaveHybridSdfGpuSnapshot.h` Input samples are packed as two signed 16-bit values per uint32 word. Caller validates page references against this exact immutable payload.
- 29 `LumaWeaveHybridSdfGravity.h` Sample callback reads an immutable completed-tick physics field in world metres and returns acceleration in metres/second squared. No geomet
- 32 `LumaWeaveHybridSdfHeightDispatch.h` 
- 129 `LumaWeaveHybridSdfHeightPyramid.h` 
- 42 `LumaWeaveHybridSdfHeightfield.h` Bilinear heightfield in region-local metres, Y up. Bounds apply to this patch only, not missing neighbouring terrain or caves.
- 26 `LumaWeaveHybridSdfIntervalReduce.h` Convert intervals to upper endpoints and charge maximum interval width to the existing per-brick error. Unknown intervals remain invalid.
- 48 `LumaWeaveHybridSdfJobs.h` Submission must cover every encoded operation, even partial failures.
- 50 `LumaWeaveHybridSdfPipelineOwner.h` Host supplies explicit ordering callback between passes. Scratch packed output is copied into inactive arena before publication. No readback
- 35 `LumaWeaveHybridSdfPlanetCaverns.h` Subtract anchor before adding radial vector to avoid unnecessary world translation.
- 28 `LumaWeaveHybridSdfPlanetDispatch.h` 
- 36 `LumaWeaveHybridSdfPlanetInvalidation.h` 
- 19 `LumaWeaveHybridSdfPlanetPrecision.h` Rationalized radial difference, avoiding subtraction of large radii. Frame origin must be center + radialUp * anchorRadius.
- 39 `LumaWeaveHybridSdfPlanetRegions.h` Unique within planet, including level and face.
- 28 `LumaWeaveHybridSdfPlanetTerrain.h` Sample returns radial surface radius for a unit direction. The caller certifies complete spherical coverage and global angular Lipschitz bou
- 50 `LumaWeaveHybridSdfPublicationQueue.h` Read returns optional GPU metadata from a completed readback. A missing readback remains pending. Stale work is retired only after fence.
- 33 `LumaWeaveHybridSdfReadback.h` RHI callback executes on owner thread. Request inside frame, outside encoders, after generation commands. Host retains GPU buffer until call
- 30 `LumaWeaveHybridSdfRegionalPlanet.h` 
- 43 `LumaWeaveHybridSdfRequests.h` pending(key) must cover in-flight generation and upload requests. Lower score is more urgent. Limit bounds temporary storage, not scan time.
- 60 `LumaWeaveHybridSdfResidency.h` Only after verified GPU publication and completion.
- 29 `LumaWeaveHybridSdfRetain.h` Source and destination page indices are resolved by world/region brick key by the host. GPU page metadata is copied only for identical physi
- 44 `LumaWeaveHybridSdfRevisions.h` Call once for each complete, ordered dirty batch before acknowledgement. Missing epochs require reset, since their dirty bounds may have bee
- 36 `LumaWeaveHybridSdfSign.h` 
- 27 `LumaWeaveHybridSdfSignedGpuQuantize.h` One workgroup per brick. Each lane owns complete packed words. Metadata: scale, conservative error, invalid count, sample count.
- 36 `LumaWeaveHybridSdfSignedInterval.h` Negative inside solid, positive outside. Interval encloses a certified signed field; unknown is represented by nullopt, never by zero.
- 52 `LumaWeaveHybridSdfSignedQuantize.h` 
- 64 `LumaWeaveHybridSdfSnapshotCoordinator.h` 
- 57 `LumaWeaveHybridSdfStrataAdapter.h` Transform maps source vertices to region-local metres. Certificate callback returns a conservative two-sided error in metres, not raster geo
- 34 `LumaWeaveHybridSdfStreamingExecute.h` Host owns both arena leases, clears destination page table before execution, supplies stable revisions and orders GPU writes. Failure must d
- 47 `LumaWeaveHybridSdfStreamingPlan.h` Source CPU mirror must contain only confirmed GPU resident pages. Both clipmaps must use identical grid metric and brick layout.
- 40 `LumaWeaveHybridSdfStreamingRuntime.h` Source mirror and destination grid are immutable for this transaction. Submit must return a fence covering all encoded operations, including
- 41 `LumaWeaveHybridSdfSurfaceCertificate.h` For each subtriangle, distance at one vertex plus maximum edge length bounds the distance everywhere on that subtriangle by 1-Lipschitz cont
- 43 `LumaWeaveHybridSdfSurfaceRefine.h` Callback returns signed interval of the same continuous field throughout the bracket. Opposite certified signs establish a zero by continuit
- 30 `LumaWeaveHybridSdfTerrainChanges.h` Both snapshots must describe the same regional grid. Caller guarantees all changed vertices are included, and publishes only on the owner th
- 89 `LumaWeaveHybridSdfTerrainPipeline.h` Host owns scratch buffers, ordering, inactive arena reservation and publication verification. Error includes interpolation and rounding.
- 34 `LumaWeaveHybridSdfTunnel.h` Polyline tunnel: exact union of capsule volumes, subtracted in order. Caller supplies stable unique entity IDs and a certified approximation
- 53 `LumaWeaveHybridSdfVolumeChanges.h` Any intersection in the program makes local edit influence uncertain.
- 30 `LumaWeaveHybridSdfVolumeTraceDispatch.h` Host validates resident page identity, ray payload and numeric error, and holds immutable atlas and ray buffers until submission completion.
- 42 `LumaWeaveHybridSdfVolumetricTrace.h` Sample callback receives position and unit direction. It must certify complete geometry coverage, interpolation error and forward coverage e
- 25 `LumaWeaveHybridSoftContactRays.h` Local lights include spots after host cone/range culling. Invalid rays are unknown, not visible. Host supplies regional coordinates and bias
- 70 `LumaWeaveHybridSurfaceAttribution.h` 
- 39 `LumaWeaveHybridSurfaceMaterials.h` Host supplies certified nearest-hit material identity from geometry. SDF distance alone cannot establish material identity. Constant PBR par
- 34 `LumaWeaveHybridSurfaceMetadata.h` Metadata must follow packed BVH triangle order and immutable snapshot. Normals are supplied in regional coordinates. No nearest-hit certific
- 43 `LumaWeaveHybridSurfaceShading.h` Material gather certifies hit identity and texture availability before PBR. Lighting gather supplies direct and previous irradiance, rejects
- 36 `LumaWeaveHybridTemporal.h` Motion.xy maps current pixel index to previous pixel coordinates; motion.z is expected previous linear depth, motion.w validity. Host certif
- 26 `LumaWeaveHybridTextureArraySample.h` One resident 2D array per batch; validity.y is layer index. Host certifies texture generation, mip interval, matching sampler repeat/linear
- 20 `LumaWeaveHybridTextureFootprint.h` Log-space evaluation avoids overflow in the footprint product.
- 26 `LumaWeaveHybridTextureSample.h` One resident 2D texture per batch. Host certifies texture generation, mip interval, matching sampler repeat/linear policy and color space. Z
- 28 `LumaWeaveHybridUpsample.h` 
- 56 `LumaWeaveHybridVirtualTexture.h` 
- 38 `LumaWeaveHybridVtFeedback.h` One VT resource/snapshot per batch. Host filters resident/pending pages, merges screen feedback, loads payloads and stages via VirtualTextur
- 27 `LumaWeaveHybridVtGpuFeedback.h` Fixed two records per ray, zero priority means invalid. No atomics. Host retains resource snapshot and filters resident/pending pages.
- 45 `LumaWeaveHybridVtReadback.h` 
- 40 `LumaWeaveHybridVtStreaming.h` Load must be a nonblocking ready-payload lookup, not disk IO. Caller owns pending tracking, resource generation, GPU atlas read leases and d
- 63 `LumaWeaveLegacyBridge.h` Explicit, opt-in adapters: one source ID can feed existing LightSystem, new LumaWeave direct shading, and the GiDynamicRuntime point-light d
- 104 `LumaWeaveMobileFallback.h` Explicit low-end/mobile fallback through existing LightSystem's raster map. Uses its one-fetch indirect ground light map and optional eight
- 84 `LumaWeaveSdfBvh.h` SPATIUM median-split hierarchy: leaves of at most 8 triangles, split on the longest bounds axis at the centroid median (nth_element), preord
- 43 `LumaWeaveSdfClipmap.h` Caller supplies all active cameras; union prevents one camera evicting another. Radius and level count are deliberately bounded to limit CPU
- 38 `LumaWeaveSdfFrame.h` Unique stable grid identity, not a camera ID. Distinct planetary patches must have distinct identities in SparseSdfWorld.
- 47 `LumaWeaveSdfGeneration.h` Reference unsigned surface distance; no inside/outside claim for open meshes. Geometry must be a complete immutable snapshot within the trun
- 59 `LumaWeaveSdfGeometryCache.h` 
- 42 `LumaWeaveSdfInvalidation.h` For truncated distance fields only: influence must cover the full truncation radius plus generation error. Untruncated fields require global
- 52 `LumaWeaveSdfJobs.h` Owner thread only. Workers receive value tickets and return immutable bricks.
- 45 `LumaWeaveSdfSampling.h` Conservative only for exact signed-distance samples with bounded error.
- 63 `LumaWeaveSdfStreaming.h` Bounded attempts, including failed uploads. Call inside ordered GPU frame.
- 57 `MacroResidualReliefRay.h` CPU reference of the exact selected-triangle residual equation. Reuses the bounded combined-field root oracle, not another mesh solver.
- 68 `RetirementDiagnosticRing.h` Bounded, owner-thread diagnostic ring for GPU resource retirement. Captures only metadata; never holds a Model, gfx handle or completion tok
- 71 `RetirementStatusReplay.h` Deterministic GPU-fence status replay for native test and diagnostics. This is NOT a gfx::Device backend and never produces a real GPU proof
- 129 `SunVsmResidentCostPolicy.h` Diagnostic only. Workload identity must be independently certified by the benchmark owner (same scene revision, camera, projection, extent,
- 25 `TerrainControlRasterGraph.h` Asset-time bridge for the canonical CPU graph evaluator and its mip builder. Only the scalar height output is accepted; no GPU handle is tre
- 158 `TerrainControlRasterPackage.h` An explicit file per mip keeps the artist's filtering for colour, normals and height. All three packed domains follow the terrain-pbr array
- 36 `VirtualShadowVisibilityProvider.h` CPU reference adapter. Fetch must represent the exact certified atlas and table at the supplied stamp (e.g. diagnostic readback). Never issu

### engine/scene

- 161 `SceneResourcePipeline.h` Optional composition of SceneLoadCoordinator with a budgeted resource owner. Not an ECS system: all calls must be on the same host/owner thr

### engine/sim

- 28 `CameraProjectLoader.h` Nemi LENS: reusable, game-independent startup loader for cameras.json. The application owns World and SceneHierarchy and explicitly calls th

### engine/toolkit

- 102 `BuildingStreamPolicy.h` Presentation-only streaming policy. Never changes authoritative instance placement, collision, navigation, ECS or dynamic aperture state.

### engine/view

- 34 `MotionWeaveCameraFrame.h` Nemi LENS + MotionWeave: borrowed visual frame that reuses a single animation evaluation across multiple ECS cameras. No game-module depende

### engine/world

- 34 `PersistentEcsPolicy.h` Journal schemas also need a checkpoint baseline. Capture at a quiescent finalized barrier; output is sorted by stable schema ID.
- 33 `SpectraBox3DCollision.h` Optional Box3D adapter; include only in a host linked to NEMI::physics.
- 74 `TerraWeaveCavernsLumaSceneOwner.h` Explicit flat-world native Caverns -> existing checked mixed scene owner. No regeneration from collision triangles, no second GI/BVH owner,
- 49 `TerraWeaveNativeSceneDraw.h` Borrowed only for WorldScene::draw. All references belong to the same committed host frame. The underlying renderer pins GPU resources until
- 35 `TerraWeavePlanetSnowBridge.h` Read-only spherical terrain consumer. It samples the existing canonical substrate and the PHYSIS snow column; does not write Surface corners
- 123 `TerraWeavePlanetSnowFineSurface.h` Optional fine snow capture at the existing serialized PHYSIS barrier. Uses the same coarse triangle diagonal and committed contact residual;
- 36 `TerraWeaveSnowBridge.h` Explicit host composition: TerraWeave supplies the REAL substrate height (including edits); PHYSIS supplies the committed snow column. Do no
- 21 `UnifiedBackupRecovery.h` 
- 175 `WorldSceneResourceBridge.h` Concrete bridge: scene dependency -> existing world::WorldScene streamer. Reuses WorldScene's AsyncChunkStream, NEREID water/cascades and sh

## Описано в документации или навыках, но в движке, играх и примерах не подключено: 178 файлов, 26773 строк


### apps/editor

- 90 `EditorTransformGizmo.h` Shared screen-space hit-testing for editor Move gizmo handles. Geometry/persistence stays in genre-specific adapters; the interaction policy
- 77 `PhysisGizmoGeometry.h` PHYSIS Stage 22: presentation-only geometry for field marquee and world axes. No ImGui, genre module, physics scene or ECS side effects.

### apps/editor/core

- 124 `VisualAssetDependencyService.h` Editor-owned, window-independent source watcher for visual assets. Runs only on the editor/presentation thread; no renderer or ECS state. Ch

### apps/studio-native

- 34 `StudioBuildingTextureResolver.h` Studio-specific adapter: use the existing AssetIndex/.meta GUID identity. The asset loader still owns decoding, GPU upload and symlink/path

### engine/animation

- 137 `LocomotionPresentation.h` Presentation locomotion helpers for any rigged character (no game-specific, no gameplay authority): * RootMotionRoute: a looping script of g

### engine/buildings

- 164 `BridgeWorldIntegration.h` Stage 4: Live world integration between ARCHON BridgeGenerator, NEREID water (WaterFlowObstructionComponent for river piers & cutwaters, Wat
- 40 `BuildingPhysisObstruction.h` Optional PHYSIS Box3D broad-phase guard for moving building leaves. Only include/link this file when the project already uses Box3D.

### engine/character/vivid

- 75 `SculptGpuColorPixelOracle.h` Stage 7AX — explicit single-pixel GPU colour vs triangle-ID coverage contract. The *caller* owns same-frame screen and RHI ID readbacks; thi
- 106 `SculptGpuRendererMaskSources.h` Stage 7BA: renderer-derived bounded set of independent GPU Mask blockers.

### engine/core

- 45 `FixedCurves.h` Formula bodies live in CurveKernels.h (shared with the float presentation curves); this header adds the overflow guards of the Q47.16 repres
- 60 `FixedNumerical.h` Callbacks return optional<Fixed>; invalid samples abort the calculation.
- 61 `FixedQR.h` Modified Gram-Schmidt, thin QR, full column rank required.

### engine/destruction

- 153 `Adapters.h` SHATTER D7: adapters from the older destruction paths onto the SHATTER owner.
- 104 `DestructionDebris.h` SHATTER D4 float-mode bridge: Box3D (physics::Scene) moves SHATTER debris bodies marked external (destruction::DebrisSettings::external, hon
- 125 `Net.h` SHATTER D8b: network helpers.

### engine/fluid

- 47 `LiquaBox3D.h` Float-mode bridge between LIQUA and Box3D bodies (engine/physics/World.h): the physics engine owns the bodies, LIQUA reads their poses befor
- 61 `LiquaLatticeEcs.h` Shape bounds are checked before allocating any populations. No scratch storage in saves.

### engine/fx

- 39 `FxLumaBridge.h` Particle lights ("light" module) -> LumaWeave sources with stable identity. A host that shades direct light with Luma publishes these instea
- 25 `SpectraCheckpointFileIO.h` Trusted native caller selects path; never expose unrestricted paths via IPC.
- 26 `SpectraTimelineCheckpoint.h` Cover clock metadata and payload, with CRC field zeroed.

### engine/gfx

- 122 `TextureMipResidency.h` Nemi texture mip residency planning; CPU-only presentation policy. Request the coarsest mip of every layer/face first. Never expose a sample
- 260 `TextureResidentStreamer.h` Nemi game-independent GPU texture residency facade. Combines owned, frame-budgeted staging with per-mip/face residency and generation-safe u

### engine/grpc/pb

- 287 `Pb.h` Protobuf wire-format runtime for code generated by tools/protoc/nemi_protoc.py. Header-only, no allocations beyond the output string, no exc

### engine/livepatch

- 62 `LivePatchSettingsAdapter.h` Adapter for the EXISTING presentation settings owner. The host must exclusively lease its HotReload slot (including pending state) from prep

### engine/markup

- 101 `MarkupPixelReadback.h` The render owner supplies already-written, full-resolution linear RGBA8 ID and optional depth attachments. This is a readback adapter, NOT a

### engine/meta

- 73 `DifficultyExperiment.h` Server-only routing of a reviewed game.json plan. Keep player keys on the host. An empty arm means no assignment or telemetry (including ran

### engine/nav

- 124 `GridPathfinding.h` Grid navigation on 8-connected grids: the searches of the Fledge package `navigation` (engine/fledge/GridWays.h) for a NavGrid with GridLink
- 42 `NavGround.h` A navigation mesh from triangle geometry (docs/nav.md "Generation"): floors and steps from engine/fledge/NavGround.h, rooms, doors and paths
- 260 `SparseNavVolume.h` Sparse navigation volume (NAV stage 3 foundation): the one walkability source every sparse 3D search reads (engine/fledge/SpaceWays.h throug
- 39 `StaticMeshScene.h` GPU-TWIN: exempt — level-load decoding of static indexed triangle data. Read an untransformed mesh asset in physics::Scene JSON format. Reje
- 142 `VolumeNavigation.h` Volume navigation (NAV): paths through free 3D space on a bounded occupancy grid built from boxes inflated by the agent radius. The cheapest

### engine/net/lockstep

- 23 `Lockstep.h` Lockstep multiplayer module: one include for everything a deterministic input-lockstep game needs.

### engine/net/replica

- 117 `EcsRpcLua.h` The host owns the VM and must retire it before destroying its endpoint. No code or function names from the network are evaluated in Lua.

### engine/physics

- 71 `NexusImpulse.h` Host scene handles must be resolved from live entities after a scene rebuild. Keep this independent of health, movement, and any fixed locks
- 108 `PolarisBox3D.h` Host-owned mapping rebuilt from live handles at the pre-step barrier. Use one Scene per gameplay World. Resolve handles again on restore.
- 110 `StaticBoxBatch.h` Static rigid box batch registration in a host-owned physics scene. This is a runtime resource lease, not an ECS state store or physics solve
- 12 `StaticBoxPersistence.h` 
- 40 `StaticBoxReference.h` Immutable asset identity/revision and scene-local Y-up translation, in metres.
- 23 `StaticBoxScene.h` Adapter to the existing optional NEMI::physics target; creates one static Box3D body per box, not a single multi-shape body. No new world.
- 67 `StaticBoxSimulation.h` Opt-in during module setup. The persistent component is the only saved state.

### engine/render

- 47 `EcsLumaModelRender.h` Universal ECS presentation integration. The same hierarchy-derived ModelDraw is registered and captured; no ECS state or asset is duplicated
- 92 `EcsStaticModelRender.h` Universal presentation adapter for immutable ECS renderables.
- 128 `ExrOpenExr.h` Optional full OpenEXR 3.x library reader for native Nemi textures. Supports common lossless/lossy scanline compressions (ZIP/ZIPS/PIZ/B44/ P
- 118 `GeometryClipmapBlocks.h` Immutable block ranges of the EXISTING five clipmap index variants. The original triangles are reordered, never retessellated. A two-cell bl
- 1637 `GeometryClipmapGpuRenderer.h` Opt-in RHI clipmap geometry and bounded, fence-safe atlas owner. No backend-specific API calls, no ownership of terrain or the graphics devi
- 187 `GeometryClipmapGpuShaders.h` GeometryClipmap RHI diagnostic surface/depth shaders. Production PBR, shadow receiving, GI and motion receivers remain separate integration
- 56 `GeometryClipmapHeightRhi.h` RHI bridge for a host-owned height texture array. It neither owns a Device nor allocates/destroys texture resources implicitly. The render h
- 440 `GeometryClipmapMacroCombinedReliefShaders.h` Combined terrain relief is not a single bilinear chart. Use the actual canonical terrain taps and conservative slope certificates for bounde
- 232 `GeometryClipmapMacroGrainShaders.h` Optional source permutations for the same-ray MACRO granular terrain path. No new mesh, geometry selection or shader-side grain implementati
- 262 `GeometryClipmapMacroReliefShaders.h` Array adapter for the canonical MACRO continuous height ray. Keep the existing grain, PBR, tile crop and depth/metadata ABI. No second solve
- 215 `GeometryClipmapMacroReplay.h` Frame-local adapter to the canonical MACRO selected-command ledger. Captures original encoded terrain ranges and U1; the canonical replay he
- 647 `GeometryClipmapMacroResidualShaders.h` Exact selected-triangle residual over the already uploaded displacement. Reuse the canonical signed height fetch and periodic bilinear ancho
- 44 `GeometryClipmapMacroShaders.h` Use MACRO's canonical procedural colour kernel in the existing terrain PBR fragment. Geometry, depth, material sampling and VT feedback stay
- 372 `GeometryClipmapMaskedCoverage.h` Whole-cell masked coverage over immutable clipmap blocks. Blocks crossing a tile boundary are not clipped or guessed: keep the original tile
- 209 `GeometryClipmapPbrShaders.h` Opt-in direct-array PBR color variants for the existing clipmap lattice and seam geometry. Both use the same material fragment implementatio
- 46 `GeometryClipmapReceiverShaders.h` Same material, normal and lattice as ordinary PBR; output only the existing LumaWeave receiver ABI. No analytic fragment depth or mesh owner
- 261 `GeometryClipmapRenderer3DBridge.h` Diagnostic Renderer3D adapter using existing opaque and sun-shadow hooks. Optional direct-array PBR uses the canonical sun shadow receiver.
- 193 `GeometryClipmapSeamTransition.h` Presentation-only seam replacement geometry. No skirts, no overlap with the original blocks. Every boundary breakpoint remains an actual ver
- 224 `GeometryClipmapSurfaceSource.h` Read-only triangle views of the ACTUAL selected clipmap index ranges. Used by consumers such as MACRO to sample existing surfaces, not to cr
- 362 `GeometryClipmapVirtualShaders.h` Terrain VT color and feedback permutations. The physical page lookup, parent fallback, LOD and page-ID encoding remain canonical gfx helpers
- 12 `GiPresentationPolicy.h` Portable GI presentation admission. CPU RGBA32F probe atlases are sampled textures, not HDR render targets: GLES 3.0 can read them into a no
- 341 `Ktx2Libktx.h` Optional production KTX2 ETC1S/BasisLZ + UASTC LDR decoding using Khronos libktx. No vendored codec: enable NEMI_TEXTURE_WITH_LIBKTX in CMak
- 87 `LumaWeaveDdgiSpatialGpu.h` Index must be built from this exact validated snapshot.
- 47 `LumaWeaveDdgiSpatialIndex.h` Insert each surfel into every cell intersecting its support AABB.
- 11 `LumaWeaveDdgiSpatialLookup.h` 
- 47 `LumaWeaveHybridTracePass.h` Caller guarantees matching ray/output extents, valid packed atlas and GPU visibility. Output RGBA32F: status, projected segment t, confidenc
- 35 `LumaWeaveHybridTracePolicy.h` Capabilities describe ready resources, not merely API support. Budgets are admission limits, not measured GPU timings.
- 77 `LumaWeaveScreenTrace.h` Intersect each hierarchical cell with the projected line segment. Traverse children in entry order; min/max bounds conservatively reject cel
- 69 `MacroCoating.h` CPU reference of the same single-layer effective PBR blend as GLSL/MSL. No geometry, accumulation, mass, transparent slab or multi-layer BSD
- 59 `MacroCombinedReliefRay.h` Bounded reference for continuous fields that are NOT one bilinear chart (e.g. detile weights and terrain material height contrast). The call
- 161 `MacroMicroShadow.h` CPU numerical oracle for MACRO's bounded directional grain visibility. Same canonical sites, radii, height fade and clipping as the live vie
- 22 `MacroSnowpackBridge.h` Read-only PHYSIS -> MACRO optical adapter. No mass, geometry or clock.
- 57 `ModelVirtualTextureArchiveBinding.h` Safe, game-independent bridge from a published immutable VT archive to the model renderer's opt-in VT material binding. Never guess archive/
- 297 `RenderResourceOwnerGroup.h` Nemi render: non-owning, game-independent resource owner aggregation. Count resource allocations once by owner, Model identity, and shared g
- 28 `ResourceRetirementQueue.h` Game-independent, host-owned retirement queue. It never infers GPU completion from frame number, wall time, or guessed frames in flight. Fen
- 694 `SunVirtualShadows.h` Virtual sun shadows for a scene drawn with the host's own shaders: a planet, a voxel world, a crowd of instances. Works without Renderer3D o
- 79 `TerraWeaveCavernsEditedSceneTransaction.h` Stage25: glue from CPU-prepared cave edits to real GeometryScene staging. SpatialWorld/Box3D/NavMesh prepare operations must be supplied by
- 124 `TerraWeaveCavernsPresentationLeases.h` Caverns stage 9: per-chunk presentation lease and safe fallback routing. This is a pure owner-thread decision state: it does not call Render
- 57 `TerraWeaveCavernsPreviewPacer.h` Caverns Stage32: frame-paced GPU preview upload admission. Pure C++20 policy, no RHI ownership, timers or hidden background work. Called onc
- 38 `TerraWeaveCavernsStrata.h` Cave mesh presentation contract for STRATA. Pure revision routing metadata. No STRATA GPU APIs here: GeometryScene remains the sole STRATA o
- 323 `TerraWeaveVirtualAtlasArchive.h` Runtime TerraWeave Atlas -> versioned VT page archives and safe stream swap. Uses the generic gfx::VirtualTexturePageArchiveWriter: no dupli
- 383 `TerraWeaveVirtualAtlasDomains.h` TerraWeave multi-domain VT sampling and GPU feedback routing. Independent Forest/Horizon/impostor archives each own a page table, physical a
- 240 `TerraWeaveVirtualTextureFeedback.h` TerraWeave -> game-independent Virtual Texture feedback integration. Forest/Arbor, impostors and Horizon submit ordinary render::ModelDraws
- 124 `TerrainControlAtlasPool.h` Bounded owner-thread GPU atlas cache. Presentation only: the control map remains authoritative and does not depend on camera or GPU resource
- 336 `TerrainControlDisplacement.h` Presentation-only, metric material displacement for the existing clipmap lattice. No new mesh, physics height source or material owner. Host
- 287 `TerrainControlFarPages.h` Bounded categorical far control windows. These are presentation pages, not a second authoring map or filtered material VT domain.
- 139 `TerrainControlFarPool.h` GPU owner for complete categorical page-window snapshots. Reuse the existing Device budget and the same fence/lease protocol as near control
- 234 `TerrainControlMacroAssetImport.h` Asset-time adapter for the existing terrain material publication. The importer supplies decoded immutable pixels of its ACTUAL resolved PBR
- 113 `TerrainControlMacroGrains.h` Native MACRO grain-only palette ABI for the selected terrain chart. Grain-only slots and continuous-relief slots share the frame-local U6 AB
- 103 `TerrainControlMacroProfiles.h` Terrain palette adapter for the canonical MACRO material contract. No second profile schema, texture asset owner or normal integration solve
- 251 `TerrainControlMacroRelief.h` Asset-time publication of canonical MACRO signed height charts for terrain. The existing material asset owner allocates, uploads and retires
- 260 `TerrainControlMacroSampling.h` Screen-driven MACRO candidate sampling on existing terrain triangles. Reuses canonical MACRO grids, projection, normal relief and appearance
- 143 `TerrainControlMapRhi.h` Camera-local presentation cache of the world control map. Fixed material texel spacing (NOT geometry LOD): categorical IDs must never be ave
- 130 `TerrainControlMaterial.h` Shared material-palette resolution and numerical sampling contract. The existing texture asset/streaming owner retains all texture handles.
- 303 `TerrainControlPbrBinding.h` Per-view terrain material publication. Phase tables use the same Device allocation ledger and real completion timeline as the geometry/contr
- 257 `TerrainControlSamplingShaders.h` Reusable fragment sampling functions; no implicit shader compilation, pipeline/texture ownership or binding slots. Use with linear RGBA8 con
- 232 `TerrainControlVirtualBinding.h` Adapter to the existing indexed virtual texture streamer. No duplicate page table, disk queue, residency cache or texture allocation. All mu
- 228 `VirtualTextureDeformedFeedback.h` Opt-in model VT feedback using the same GPU deformation source as Renderer3D: skin palettes (U3), baked joint texture (tex7) and morph delta
- 240 `WalkLoopQuality.h` MotionWeave: objective quality of a looping, root-motion walk clip (any rig, any source).

### engine/scene

- 93 `PrefabStaticAuthoring.h` Nemi editor/content pipeline: immutable prefab config definitions. Strict, versioned JSON authoring -> typed native PrefabStaticCatalog<T>.
- 193 `PrefabStaticDomainRegistry.h` Multi-domain immutable prefab configuration composition for Nemi. Multiple independent config types (weapon/AI/inventory/etc) are assigned t
- 131 `PrefabStaticInspector.h` Read-only runtime inspector bridge for immutable prefab configurations. Native modules may call this from inspectComponents(World&,Entity,Js
- 112 `PrefabStaticSceneBinding.h` Nemi immutable prefab definitions -> real SceneLoadCoordinator spawn API. Intentionally no mutation of SceneAsset, global World state, or im
- 142 `SceneCollisionBridge.h` Optional SceneLoadCoordinator dependency adapter that reuses the existing world::CollisionStream and its hashed, asynchronous chunk preparat
- 43 `SceneCollisionPersistence.h` Optional authoritative content-identity binding for host-side collision namespaces. Range leases and CollisionStreams are non-authoritative,
- 118 `SimulationHost.h` Host several independent deterministic Simulations in one process. This is NOT a second entity namespace inside the same ECS World: each Sim

### engine/sim

- 165 `PrefabStaticCatalog.h` Game-independent immutable prefab configuration catalog. Builds one StaticTable<T> per config domain, reusable by many scenes and independen
- 31 `SceneHierarchySystem.h` Opt-in integration of the deterministic Parent hierarchy into Simulation. Install after GameModule::setup creates its initial ECS entities.
- 360 `SharedStaticComponents.h` Nemi immutable/shared ECS component storage. Opt-in adapters over the production deterministic Sparse Set. No ECS core changes, no pointer h
- 33 `SharedStaticPersistence.h` Versioned persistence helpers for interned shared / sealed static ECS components. Call during GameModule::setup, before Simulation registry

### engine/spatial

- 212 `BoundingSphere.h` Bounding spheres for float points. minimalBoundingSphere: smallest enclosing sphere, Welzl's algorithm in Gaertner's iterative move-to-front
- 110 `BvhRotations.h` BVH tree rotations (Kensler 2008; SPATIUM stage 45) for a binary FloatBoxHierarchy, e.g. after refits of moving geometry. At an inner node N
- 85 `CascadedShadowCulling.h` Cascaded shadow-map caster culling (SPATIUM stage 45). The camera frustum is cut into cascades at practical split distances (blend of logari
- 259 `ClusteredLightGrid.h` Clustered (froxel) light assignment, SPATIUM stage 44. CPU reference and fast CPU binner; GpuClusteredLights.h runs the same test on the GPU
- 343 `CompressedWideBvh.h` SPATIUM stage 44: compressed 8-wide BVH (CWBVH-style, Ylitie et al. 2017). One 80-byte node holds up to eight children: a float32 origin, on
- 95 `CpuOcclusionRaster.h` CPU software occlusion (SPATIUM stage 42): rasterise occluder triangles into a conservative farthest-depth buffer, build an HZB with the hal
- 57 `IncrementalVisibility.h` Moving-camera visibility over a Bvh (SPATIUM stage 40g). Keeps the sorted visible ID set of the last region. While the caller-supplied tree
- 97 `InterestManagement.h` Area-of-interest (network relevance) for N-D integer positions (SPATIUM stage 42). Each update rebuilds a SortedCellGrid snapshot of entitie
- 171 `MeshSdf.h` Signed distance to a closed triangle mesh and dense SDF volumes (SPATIUM stage 45). Distance: closest point over a FloatBoxHierarchy of tria
- 226 `MotionBvh.h` Motion BVH (SPATIUM stage 44): each entry moves linearly from bounds b0 at t=0 to bounds b1 at t=1 (min and max corners interpolate independ
- 86 `NeighborList.h` Verlet neighbour lists for point sets (crowds, boids, particles on CPU). build() stores, for every point, all others within radius+skin; upd
- 39 `PairEvents.h` Persistent overlap-pair cache with begin/end events (SPATIUM stage 42), for triggers and sensors. Feed the current sorted unique pair list f
- 31 `ParallelQueryBatch.h` Deterministic parallel batch query. The caller supplies its own scheduler as parallelFor(chunkCount, fn(chunkIndex)) — SPATIUM owns no threa
- 106 `PortalVisibility.h` Cell-and-portal visibility (SPATIUM stage 42) for interiors, caves and buildings. Depth-first through portals: each portal polygon is clippe
- 304 `PotentiallyVisibleSet.h` Precomputed potentially visible sets (SPATIUM stage 44) for static cell/portal graphs: the offline counterpart of PortalGraph's runtime walk
- 243 `RayPacket.h` Coherent ray packets over the integer SPATIUM Bvh (SPATIUM stage 44).
- 95 `SdfPrimitiveBvh.h` BVH over SDF primitives (SPATIUM stage 45): the union (min) of many spheres, rounded boxes and capsules answered in O(log n) instead of O(n)
- 88 `ShadowCasterCulling.h` Directional-light shadow-caster culling (SPATIUM stage 42). A caster can shadow something the camera sees only if its shadow volume (the box
- 164 `ShapeCast.h` Shape casts (SPATIUM stage 45): sweep a box with half extents `extent` rounded by `radius` (radius only = sphere cast, extent only = box cas
- 274 `SparseBrickVolume.h` Sparse voxel volume (VDB / brickmap style): a top-level ordered index of 8x8x8 bricks keyed by integer brick coordinates, each brick holding
- 172 `SparseVoxelOctree.h` Sparse voxel octree (SPATIUM stage 45) over a 2^L cube of unit voxels. Pointerless breadth-first layout (also the GPU layout): an inner node
- 137 `SphereIndex.h` Points on a sphere (SPATIUM stage 48): unit directions in Q16 raw units (Fixed raw, |v| = 65536), bucketed by the cells of a CubeSphere. Dis
- 182 `SphereTopology.h` Spherical cell topologies (SPATIUM stage 49): one interface for cell grids on a sphere, so searches, fields and queries work on any of them.
- 113 `TemporalVisibilityTypes.h` A cache is scoped to one world, view and pass. Epochs change on topology, origin, predicate policy or per-object version rollover. A camera

### engine/view

- 48 `SpectraSocketPose.h` SpectraFX native socket pose adapter. Consume existing View/MotionWeave model-space node matrices; never evaluate an animation graph or reta

### engine/view/game

- 96 `GameModelDemandScheduler.h` Host-owned model residency and demand policy for editor/game tooling. No renderer, GameView, game rules, or GPU dependency. All methods are
- 196 `GameModelSourceDependencies.h` Authored and resident visual-source dependency index for any host. The index contains no GPU objects, animation players, ECS state or game d
- 45 `NereidLegacyWaterAdapter.h` Read-only legacy editor waterNetwork -> NEREID import bridge. This adapter is allowed to depend on unit/editor-time GameWater; the public NE

### engine/world

- 69 `CaveMovementPhysics.h` Stage43: authoritative collision callback for shared ECS Cave routes. Uses the SAME native SpatialWorld and optional Box3D Scene as game act
- 144 `GiTerraWeaveResidentBridge.h` Explicit read-barrier consumer for TerraWeave::TerrainPatchResident. The real TerraWeave headers are intentionally NOT imported from its act
- 71 `NereidCascadeEcsPresentation.h` Read-only ECS -> waterfall/cascade presentation adapter. This is not authoritative simulation state and performs no GPU allocations.
- 150 `NereidCascadeSprayBridge.h` Optional NEREID waterfall-to-SpectraFX bridge for continuous bottom spray. The host owns SpectraFX graphs, update/render; NEREID supplies op
- 47 `NereidConfluenceEcsPresentation.h` NEREID Stage 42 — immutable ECS confluence snapshot for WorldScene. Call after a completed ECS read barrier, and publish water surfaces from
- 54 `NereidEcsPresentation.h` Read-only ECS -> NEREID presentation bridge. No ECS mutation or game-specific state; the caller chooses when to publish the snapshot.
- 17 `NereidPrismaBridge.h` NEREID -> Prisma: explicit per-frame read-only optical adapter. Use on the presentation thread before Renderer3D::render(...,&postFx). Never
- 73 `NereidSpectraFxBridge.h` NEREID -> SpectraFX: optional, game-independent presentation adapter. SpectraFX owns particle simulation; NEREID owns only effect event mapp
- 136 `PersistentWorldSession.h` 
- 277 `PhysisNatureFallHost.h` Stage 87: host-owned, deterministic fracture -> rooted-plant fall ledger. Lives outside PHYSIS core. Simulation + World own save/rollback; B
- 47 `PhysisNereidNatureBridge.h` Optional read-only PHYSIS/NEREID ECS composition for native game hosts. No core dependency inversion: PHYSIS remains independent of water, N
- 63 `PhysisPlanetSnowIntegration.h` Explicit native Simulation installation. The existing surface and weather owners provide read-only data at the fixed-tick barrier; no second
- 209 `PhysisSnowBox3D.h` Optional single-authority Box3D -> PHYSIS snow load producer. Reads the existing scene after its step, never steps/creates a scene, infers a
- 492 `PhysisTerraWeaveFallBridge.h` Stage 87: opt-in HOST bridge from PHYSIS fracture outbox to the canonical TerraWeave rooted plants and Box3D falling-body factory. This file
- 185 `PlanetSnowGiPublication.h` Explicit replacement of the host's EXISTING planetary GI terrain slots. No independent GI scene, ECS owner, new chunk IDs or overlapping ter
- 55 `RegionBackupCatalog.h` Caller holds world session lock. Full validation is opt-in and bounded per checkpoint; metadata-only listing does not certify recoverability
- 68 `SpectraTerrainProviders.h` Read-only TerraWeave Data Interfaces. No new terrain generator.
- 156 `TerraWeaveBox3DTerrain.h` TerraWeave -> optional Box3D authoritative terrain collider adapter. Reuses the exact triangle list baked for render::Model and SpatialWorld
- 122 `TerraWeaveCavernsAsyncRebuild.h` Stage 17: bounded asynchronous cave seam rebuild jobs. This header owns WORKER CPU tasks only. It must be driven on the owner thread; Geomet
- 70 `TerraWeaveCavernsEcsCommand.h` Opt-in module command adapter; no new network/replay transport.
- 144 `TerraWeaveCavernsEcsFrameBridge.h` Stage51 native projection with explicit timeline restore fencing. The runtime epoch fences asynchronous jobs; it is NOT a saved SDF revision
- 38 `TerraWeaveCavernsEcsNavigationAuthority.h` Canonical route epochs for deterministic simulation/replay. The native RuntimeFrame is a derived presentation/physics projection and MUST NO
- 90 `TerraWeaveCavernsHeadlessWorldSource.h` TerraWeave Caverns Stage40: headless authoritative SDF projection. Nemi's net::Server is a lockstep input relay, NOT a simulation host. The
- 39 `TerraWeaveCavernsNav.h` Cave surface holes -> existing TerraWeave EarthworksNavSource/ nav::Mesh. This blocks unsupported surface columns at the entrance; it does N
- 77 `TerraWeaveCavernsOwnerBarrier.h` Caverns Stage25: owner-thread visibility barrier for a whole edited batch. CPU-only protocol, not a replacement for graphics/physics staging
- 118 `TerraWeaveCavernsPublication.h` TerraWeave Caverns stage 8: host-side publication transaction coordinator. Prevents partial new revisions from being exposed as ready. It do
- 49 `TerraWeaveCavernsShaftMesh.h` CPU-only transition shaft wall, not a second surface renderer. Top ring uses terrain height callback; authored triangle planes may differ an
- 94 `TerraWeaveCavernsSnapshotWorkers.h` Stage18: asynchronous immutable full-volume rebuilds using existing Stage17 gate protocol. No mutable ECS/renderer/device access from worker
- 188 `TerraWeaveCavernsSpatialRevisionOwner.h` Nemi generic world collision publication for authored SDF volumes. No actor, character, game or navigation algorithm dependencies. Prepares
- 136 `TerraWeaveCavernsWorldRecovery.h` TerraWeave Caverns Stage40: explicit recovery workflow for a world that has entered Stage35 RecoveryRequired. Preserve last committed SDF, c
- 59 `TerraWeaveClipmapHeightSource.h` Read-only bridge to the canonical Earthworks layer. No independent soil, collision, cave or gameplay ownership. Host supplies committed edit
- 405 `TerraWeaveClipmapHybrid.h` Opt-in native diagnostic routing, not a second renderer or ECS owner. A complete source-occupancy roster and actual exterior mesh profiles c
- 161 `TerraWeaveFallenNavigation.h` TerraWeave: conservative navmesh obstacles from server-owned fallen Box3D trees/shrubs. Navigation is rebuilt from an immutable snapshot, ne
- 106 `TerraWeaveLumaWorldCasters.h` Optional exact resident rigid-model caster source for the masked Luma route. No read of collision proxies, no regeneration of terrain, no EC
- 203 `TerraWeaveMixedLumaScene.h` Opt-in synchronous host transaction for one checked Luma terrain view. Actual world/geometry/ECS submissions, not another scene traversal.
- 114 `TerraWeavePlanetSnowTrackField.h` Immutable physical contact relief. PHYSIS remains the sole owner of water and compacted bulk; canonical Surface and ECS state are read only.
- 223 `TerraWeaveReplication.h` TerraWeave: compact authoritative terrain / rooted-plant / grass deltas. Network hosts transport these bytes; no sockets, transport-specific
- 231 `TerrainControlMap.h` Game-independent terrain material authoring data. No physics/navigation holes, ECS simulation, GPU handles or camera-dependent state in this

### engine/xr

- 149 `XrHaptics.h` Nemi XR · controller haptics through the shared haptics system (roadmap xr-ar, stage X2b).
- 33 `XrRigPersistence.h` Nemi XR · rig, grab, teleport and panel persistence (roadmap xr-ar, stages X3-X6): XrRig, XrGrabbable, XrHeld, XrTeleporter and XrWorldPanel

## Нужны файлам из предыдущей группы: 59 файлов, 4899 строк


### engine/physics

- 85 `StaticBoxBindings.h` Derived transient resource cache, never a second simulation authority. Call on the Scene owner thread after ECS structural writes, before qu
- 39 `StaticBoxEcs.h` Opt-in host adapter: reads a single existing ECS World. The host schedules sync after flush and before physics queries/step. No automatic ti
- 59 `StaticBoxOrientation.h` Frame validation and the OBB SAT are SPATIUM's (engine/spatial/OrientedBox.h); these adapters keep the physics tolerances (1e-8 frame, 1 nm
- 30 `StaticBoxRestoreBarrier.h` Derived cache invalidation; serial is supplied by the existing host. A failure removes this adapter's leases and prevents the physics callba

### engine/physis

- 75 `PhysisSnowContactFootprint.h` Explicit footprint rasterization for any load producer: a foot, tyre, crawler pad or arbitrary supported object. The owner resolves real con
- 57 `PhysisSnowNativeLoad.h` Integer boundary policy for authoritative native contact producers. A native manifold supplies impulse, not contact area. The host authors a

### engine/render

- 97 `GeometryClipmapBakedMorph.h` Optional presentation-only morph publication. Exactly the floats written to the existing R32F atlas are retained for checked selected-surfac
- 86 `GeometryClipmapFarControlShaders.h` Nearest categorical far-control lookup for all existing clipmap material permutations. No filtered sample of packed material IDs.
- 75 `GeometryClipmapImportedView.h` Frame preparation for asset-time imported MACRO terrain materials. Independent of Renderer3D and scene callbacks; uses the existing material
- 41 `GeometryClipmapLocalLighting.h` Borrowed current-submission LightSystem packet. No new map, light list, texture owner or GPU allocation. Do not retain past the pass.
- 54 `GeometryClipmapLocalLightingShaders.h` Reuse canonical LightSystem diffuse/specular evaluation in ordinary terrain colour. Vertex/material prefix, VT, far control and MACRO appear
- 67 `GeometryClipmapLumaOccluders.h` Explicit visibility-only Clipmap -> existing Luma/GI BVH packet. Host supplies the COMPLETE remaining scene caster roster at the same commit
- 242 `GeometryClipmapLumaPublication.h` Explicit synchronous masked-route publication. No separate scene owner, second terrain selection, or implicit production activation.
- 154 `GeometryClipmapMacroCompositeShaders.h` Terrain adapter for MACRO's canonical anchored grain union. The grain lattice is fixed world X/Z; the height chart uses the actual terrain U
- 209 `GeometryClipmapMacroGrainDetailShaders.h` Final terrain-only analytical shader adapter. Preserve the canonical intersection and pigment kernels; change only the large-world chart tra
- 28 `GeometryClipmapMacroReceiverShaders.h` Checked displaced terrain receivers. Change only the final visible value of the canonical main MACRO shader: all hit, depth, pigment, textur
- 64 `GeometryClipmapMacroReplayShaders.h` Exact existing PBR occluder replay for the canonical MACRO tile passes. This permutation does NOT advertise an analytic hit or replace terra
- 150 `GeometryClipmapOccluderTriangles.h` Bounded CPU extraction for the exact selected ordinary clipmap lattice. No GPU mesh, no new terrain source, no camera-frustum pruning of cas
- 63 `GeometryClipmapTemporalHistory.h` Exact bounded CPU continuity stamp for static terrain camera reprojection.
- 80 `GiGpuPagedCasterPacket.h` Explicit expanded CPU caster publication using the existing BLAS cache and paged arena. GPU ownership/upload remains with the receiving rend
- 122 `GiWorldDirtyAccumulator.h` Game-independent bridge from read-only world-change events to GI dirty probes. Emit after ECS/world structural barriers, using the same worl
- 354 `LumaGpuTerrainReliefPacket.h` ALR3 terrain + ModelDraw visibility wire format. The diagnostic type cannot enter the native owner directly. A fresh, stamped synchronous ca
- 85 `LumaMixedSceneOwners.h` Explicit, borrowed per-view scene owner plan. No scene/mesh/allocator ownership.
- 56 `LumaWeaveDdgiDirectLighting.h` Visibility callback returns [0,1] or negative for unknown. Direction points toward light.
- 24 `LumaWeaveDdgiGpuLights.h` 
- 30 `LumaWeaveDdgiLightAccumulation.h` 
- 32 `LumaWeaveDdgiLightCandidates.h` 
- 23 `LumaWeaveDdgiLightReduction.h` 
- 51 `LumaWeaveDdgiLumaAdapter.h` Preserve hard-edged cones using a narrow transition.
- 16 `LumaWeaveDdgiRadiance.h` Per-ray surface input supplied by a spatial material/lighting provider. direct.rgb is incident irradiance already visibility weighted. albed
- 26 `LumaWeaveDdgiShadowQueue.h` Counter records attempted reservations; consumer must clamp to queue capacity. Caller owns actual capacities and ordered resource lifetime.
- 27 `LumaWeaveDdgiShadowResolve.h` 
- 25 `LumaWeaveDdgiShadowTrace.h` Shadow queue and fallback queue share the 48-byte record ABI. Identity transform: candidate rays are already in the SDF grid.
- 51 `LumaWeaveDdgiSpatialMaterials.h` Immutable snapshot for one grid and geometry/lighting revision. Reference nearest oriented surfel provider; no visibility inference.
- 54 `LumaWeaveDepthPyramid.h` Normalize both depth conventions to increasing distance in device depth. This is not linear eye-space depth.
- 24 `LumaWeaveHybridFallbackArgs.h` 
- 12 `LumaWeaveHybridFallbackTrace.h` 
- 36 `LumaWeaveHybridFallbackTraceDispatch.h` 
- 71 `LumaWeaveSdfGpuBuffers.h` Caller must reserve a fence-safe physical slot before uploading.
- 46 `LumaWeaveSdfGpuDispatch.h` Caller owns ray/hit capacity and lifetime and marks all referenced residency slots. A failed dispatch invalidates output; encoded partial wo
- 28 `LumaWeaveSdfGpuEncoding.h` Unsigned truncated distance encoding. Two UNORM16 samples per uint32. Shared Metal/Vulkan storage-buffer ABI, independent of native half sup
- 15 `LumaWeaveSdfGpuKernel.h` 
- 51 `LumaWeaveSdfGpuPageTable.h` One table per stable grid. Coordinates are relative to per-level brick origins. Empty entries use slotPlusOne=0. Immutable table per submitt
- 56 `LumaWeaveSdfGpuResidency.h` CPU residency metadata. Owner thread only. Upload and page-table publication must be ordered before GPU use; callers must mark every referen
- 115 `LumaWeaveSdfRuntime.h` One stable grid per runtime. Owner thread; all uploads and dispatches occur inside the same ordered device frame.
- 54 `LumaWeaveSparseSdf.h` Samples are cell-centered, distances in world metres. Unknown space is explicitly absent, never interpreted as empty space by a tracer.
- 93 `MacroBoundedReliefSearch.h` Bounded nearest positive relief intersection for nonmonotone fields. The caller certifies |H| <= amplitude and |dH/dt| <= slope*travelRate.
- 126 `MacroBoundedReliefSearchShaders.h` Shared terrain nonmonotone interval-search state machine. See the CPU oracle MacroBoundedReliefSearch.h for the mathematical contract. All c
- 56 `TerrainControlAppearanceChart.h` XY contain the low 32 bits of the signed noise cell. ZW are unsigned Q0.32 fractions. Doubling a packed axis transports its global cell and
- 35 `TerrainControlAppearanceChartShaders.h` Specialize only the planar-to-cell conversion. Pigment, footprint, sediment orientation and filtering continue to use the MACRO kernel.
- 207 `TerrainControlMacroAssetPublication.h` Render-owner-thread extension to the existing terrain asset publication. Owns ONLY the optional signed relief arrays; base/normal/height/VT
- 439 `TerrainControlMacroRayVisibility.h` Selected terrain MACRO2 / MACRO3 CPU visibility reference. Reuses exact masked lattice triangles and immutable material receipts. No GPU upl
- 82 `TerrainControlStreamedHeight.h` The upload owner supplies the same immutable bytes used for each level of its bound direct height array. The file streamer compares incoming
- 157 `TerrainControlVirtualFeedback.h` Optional terrain feedback driver. Reuses VirtualTextureFeedbackPass, its async readback decoder/prefetch planner and the existing file strea
- 29 `TerrainPbrShaders.h` Shared dielectric GGX evaluation; same no-1/pi lighting units as ModelShaders.

### engine/world

- 228 `GiWorldGeometryBridge.h` Read-only WorldScene/TerraWeave geometry publication to dynamic GI. Uses exactly the collision triangles already generated for rendering/phy
- 150 `PhysisPlanetSnowContacts.h` Explicit body/face-aware contact adapter for the existing planet snow volume owner. No planar projection or second Surface/mass registry.
- 24 `RegionCheckpointBackup.h` Caller holds source world session lock. Never modifies source files.
- 34 `RegionWalFinality.h` Host-owned, never an ECS snapshot resource. Only finalized authoritative transactions may enter this session; speculative ticks must not app

## Версии алгоритмов для видеокарты: 74 файлов, 6517 строк


### engine/animation/capture

- 312 `GpuCapture.h` MIMIC (video mocap) — GPU twins of the capture pipeline, Vulkan / GLES 3.1 / Metal from one kernel body each.
- 69 `GpuPoseImage.h` MIMIC (video mocap) — GPU twins of the pose-estimation image side (PoseImage.h), Vulkan / GLES 3.1 / Metal from one body each: the crop → NC

### engine/animation/director

- 156 `GpuMotionEval.h` Motion Director — GPU twin of the built-in provider's per-frame pose evaluation (StubMotionProvider.h evaluateStubFrame): reference clips, k

### engine/audio/gen

- 81 `GpuNoteRender.h` Sound generation: GPU twin of the note renderer (NoteRender.h, engine/fledge/sound.fdg), Vulkan / GLES 3.1 / Metal from one kernel body. One

### engine/audio/speech

- 59 `GpuSpeechRender.h` GPU twin of the VOCE speech renderer (renderSample in Speech.h): Vulkan / GLES 3.1 / Metal from one kernel body. One invocation per output s

### engine/bake

- 196 `GpuBaker.h` GPU path of the lightmap baker (engine/fledge/light_bake.fdg), Vulkan / GLES 3.1 / Metal from one kernel body. GPU-TWIN: exempt — baked outp
- 100 `GpuMeshDistanceGrid.h` GPU path of the offline mesh SDF baker (bakeMeshDistanceGrid, MeshDistanceGrid.h), Vulkan / GLES 3.1 / Metal. GPU-TWIN: exempt — baked outpu

### engine/destruction

- 86 `GpuDestructionDebris.h` SHATTER D4: GPU twin of the deterministic debris tick (engine/destruction/Debris.h: integrate, contact, apply) on Metal, Vulkan and GLES 3.1
- 155 `GpuDestructionLoad.h` SHATTER D3: GPU twins of the area damage kernel and the load paths of engine/destruction/Load.h on Metal, Vulkan and GLES 3.1 compute (engin
- 89 `GpuDestructionSplit.h` SHATTER D5: GPU twin of the runtime Voronoi split (engine/destruction/Split.h) on Metal, Vulkan and GLES 3.1 compute (engine/compute/shaders

### engine/fluid

- 64 `GpuLiquaFlip.h` 
- 37 `GpuLiquaFlood.h` Packed world-coordinate triples. The output is one uint per particle.
- 77 `GpuLiquaLattice.h` LIQUA D3Q19 twin. Bind three distinct storage buffers per tick and swap src/dst after dispatch.

### engine/game

- 78 `GpuVision.h` GPU twin of the flat-map vision pass (Vulkan, GLES 3.1, Metal from one body), bit-identical to the reference: for every viewer the cells of

### engine/game/gen

- 103 `GpuGen.h` GPU twins of the map generator's integer algorithms (Vulkan, GLES 3.1, Metal from one body), bit-identical to the CPU references: - GpuGenNo

### engine/mechanics

- 35 `GpuPolaris.h` Caller owns storage and CPU fallback. Upload via appendPair only. Each result occupies three gpuReal values. Keep both buffers alive until t
- 49 `GpuResonance.h` Device kernel advances the envelope only. Consumers derive threshold edges from the committed previous and next levels in their simulation m
- 60 `GpuUmbra.h` Preserve small offsets before float packing. A rejected primitive appends nothing.

### engine/nav

- 78 `GpuCellSearch.h` The searches over the cells of a map (engine/fledge/MapWays.h) on the GPU, bit for bit alike. The steps go there as tables (fledge::MapTable
- 96 `GpuGraphSearch.h` GPU kernel scaffolding shared with SPATIUM (engine/spatial/GpuComputeKernel.h).
- 90 `GpuGridNavigation.h` GPU kernel scaffolding shared with SPATIUM (engine/spatial/GpuComputeKernel.h).
- 110 `GpuGridPathQueries.h` GPU kernel scaffolding shared with SPATIUM (engine/spatial/GpuComputeKernel.h).
- 46 `GpuNavFunnel.h` GPU twin of the navigation-mesh funnel core (funnelCorners in NavMesh.h): one thread string-pulls one gate chain in the same Q47.16 fixed po
- 98 `GpuNavGroups.h` GPU twins of NAV stage 2d, Q47.16 fixed point (number.fdg), bit-identical: - Flock:     fledge::flock (engine/fledge/Crowd.h), one thread pe
- 104 `GpuSparseVolumeAnyAngle.h` GPU twins of spaceSight and SpaceSearch::Free / Lazy (engine/fledge/SpaceWays.h), bit-identical, from one shader body (Vulkan, GLES 3.1, Met
- 246 `GpuSparseVolumeFlowField.h` Where a field may go. For spaceField: SpaceArea with `near` = brickRadius, or with the route and the width of the corridor.
- 136 `GpuSparseVolumeHierarchy.h` GPU twins of SpaceSearch::Regions (engine/fledge/SpaceWays.h), bit-identical with the CPU (Vulkan, OpenGL ES and Metal from one body): - Cos
- 164 `GpuSphereNavigation.h` GPU twins of the ways over a sphere (engine/fledge/SphereWays.h, spatial::GeodesicSphere), the same bit for bit except where said: - Ways an
- 61 `GpuVolumeNavigation.h` GPU twins of VolumeNavigation.h, bit-identical, one thread per query: - Search: findVolumePath, an A* over 26 neighbours (keys (f, g, cell),

### engine/physics

- 29 `MeshPairCompute.h` Triangle pairs on the GPU (engine/compute/shaders/triangle_pairs.fdg), in vectors of four floats: Separate: A[3], B[3] in B's frame and the

### engine/render

- 190 `TerraWeaveCavernsGpuMesh.h` GPU twins of the TerraWeave Caverns density and marching-tetrahedra mesh (engine/world/TerraWeaveCavernsMesh.h), Vulkan / GLES 3.1 / Metal f

### engine/render/neural

- 21 `NeuralSurfaceKernels.inl` Dense layers over kWide texels at once. A value is kWide floats in a row; `w` has nIn weights and a bias per output.

### engine/render/splat

- 30 `GpuSplatLight.h` GPU twin `render.splat_light` (Vulkan, GLES 3.1, Metal from one body) of the splat light probe lanes splatLightLane() (SplatLight.h): thread
- 33 `GpuSplatProxy.h` GPU twin `render.splat_proxy` (Vulkan, GLES 3.1, Metal from one body) of the splat proxy scatter buildSplatProxyCpu() (SplatProxy.h): one th

### engine/spatial

- 58 `GpuBoxTree.h` Which of many boxes meet a box, on the GPU: one thread per question walks an R-tree that Fledge makes (fledge::boxTree) in whole numbers and
- 55 `GpuBvhRotations.h` GPU twin of optimizeBvhRotations (SPATIUM stage 45). Per pass: a depth kernel (each node walks its parent links to the root), then for every
- 57 `GpuCascadedShadowCull.h` GPU twin of CascadedShadowCull::casterMask (SPATIUM stage 45): one thread per caster box tests every cascade with the same far-extent test a
- 128 `GpuClusteredLights.h` GPU clustered light assignment (SPATIUM stage 44), same algorithm and test as ClusteredLightGrid.h. Deterministic two-pass CSR, no atomics:
- 56 `GpuConvexHull.h` GPU twin of quickhull3 for batches of small point sets (SPATIUM stage 45: collision hulls of many props, decomposition parts). One thread pe
- 53 `GpuConvexQuery.h` GPU twin of the convex queries in nemilib algorithms (SPATIUM stage 45): one thread per pair of convex point sets runs GJK distance (convexD
- 42 `GpuCubeSphere.h` GPU twin of CubeSphere::cellFromDir (SPATIUM stage 48): one thread per direction, the same face choice (largest |component|, ties X then Y t
- 61 `GpuDelaunay2.h` GPU twin of the 2D Delaunay triangulation (SPATIUM stage 45). One thread per point walks its Delaunay fan exactly like delaunayFanReference(
- 48 `GpuGeodesicSphere.h` GPU twin of GeodesicSphere::cellFromDir (SPATIUM stage 49): one thread per direction. The direction is reduced exactly like GeodesicSphere::
- 111 `GpuHierarchicalGrid.h` GPU twin of the multi-level hash grid query (HierarchicalSpatial::query, SPATIUM stage 47). packGpuHierarchicalGrid takes a snapshot: per le
- 107 `GpuHzbOcclusion.h` Portable storage-buffer HZB (Vulkan, GLES 3.1, Metal): build a farthest- depth pyramid from a float depth buffer, then classify world-space
- 77 `GpuKdTreeKnn.h` The k nearest points on the GPU: one thread per question walks the tree of fledge::pointTree and keeps the k smallest (distance^2, id) pairs
- 54 `GpuMeshSdf.h` GPU twin of MeshSdf / SdfVolume (SPATIUM stage 45). bake:   one thread per grid point walks the uploaded FloatBoxHierarchy (same stack order
- 36 `GpuMeshVoxelizer.h` GPU twin of voxelizeSolid (SPATIUM stage 45): one thread per (x, y) column gathers the triangles whose projection owns the column centre (sa
- 66 `GpuOcclusionRaster.h` GPU twin of CpuOcclusionRaster (SPATIUM stage 45): the same conservative corner-coverage occluder raster on Metal/Vulkan/GLES compute, produ
- 245 `GpuPlocBuild.h` SPATIUM stage 44: GPU PLOC build and refit (RHI compute: Metal, Vulkan, GLES 3.1). Morton keys (no division, see GpuPlocTypes.h) are sorted
- 313 `GpuPlocTypes.h` SPATIUM stage 44: GPU PLOC (Meister & Bittner 2018) binary BVH build. This header is the GPU-free CPU reference. It performs the same passes
- 77 `GpuPortalVisibility.h` GPU twin of PortalGraph::visibleCells (SPATIUM stage 45) for many viewers at once (AI sight, server-side relevance, split screen): one threa
- 90 `GpuRayQuery.h` Batched closest-hit rays against a plain wide BVH packet (buildGpuWideBvh or GpuMortonBvhBuilder output). One thread per ray walks every roo
- 34 `GpuSdfPrimitiveBvh.h` GPU twin of SdfPrimitiveBvh (SPATIUM stage 45): one thread per query point (distance + closest primitive) or per ray (sphere trace), same tr
- 36 `GpuShapeCast.h` GPU twin of ShapeCast.h (SPATIUM stage 45): one thread per shape walks the plain wide BVH packet like GpuRayQuery, with node boxes grown by
- 39 `GpuSparseVoxelOctree.h` GPU twin of SparseVoxelOctree::raycast (SPATIUM stage 45): one thread per ray runs the same empty-subtree-skipping walk over the uploaded no
- 59 `GpuSphereIndex.h` GPU twins of SphereIndex (SPATIUM stage 48), one thread per query, exact 64-bit squared chords: - cap:     every point within the query chor
- 103 `GpuSweptContacts.h` Which boxes touch when they move in a straight line, and when, as fledge::boxContacts. The ways of the movers and the boxes that stand still
- 97 `GpuTemporalVisibility.h` One cache instance per world/view/pass (switching identities cold-starts). All buffers are borrowed. Caller certifies immutable versions and

### engine/video

- 98 `GpuVideoColor.h` GPU twin of REEL color conversion (VideoColor.h): Vulkan, GLES 3.1 and Metal from one shader body. Integer arithmetic identical to the CPU r

### engine/voice

- 80 `GpuDenoise.h` GPU twin `voice.denoise` (Vulkan, GLES 3.1, Metal from one body) of the noise suppressor's per-bin update denoiseHops() (VoiceDsp.h): minimu

### engine/world

- 97 `GpuTerrainBrush.h` GPU twin of the terrain brushes in TerrainBrush.h (Vulkan / GLES 3.1 / Metal, one kernel body each). - sculpt: one dab over its sample rect

### engine/world/ground

- 37 `GpuGround.h` GPU twin of the moving slopes of GroundField (world.ground_slide): Vulkan, GLES 3.1 and Metal from one body, integers only, the same bits as

### engine/world/heat

- 62 `GpuHeat.h` GPU twin of the conduction step of HeatField (heat.conduct): Vulkan, GLES 3.1 and Metal from one body, integers only, the same bits as the C

### libraries/include/nemilib/modeling

- 23 `GpuFur.h` FUR undercoat compute twin. One vec4 per texel, max absolute error 0.002 per component vs furTexel. This kernel is for baking only.
- 70 `GpuGenerators.h` Modeling library: GPU twin of the generator element meshing in Generators.h (Vulkan / GLES 3.1 / Metal, one body). One thread per output ver
- 87 `GpuImageMatch.h` Modeling library: GPU twins of the model-from-a-picture kernels (ImageMatch.h), one body each for Vulkan / GLES 3.1 / Metal. - raster (catal
- 48 `GpuJointSweep.h` Modeling library: GPU twin of the joint sweep work items (JointSweep.h jointSweepItem), one kernel body for Vulkan / GLES 3.1 / Metal. One t
- 64 `GpuMeshOps.h` Modeling library: GPU twins of the mesh operations in MeshOps.h (Vulkan / GLES 3.1 / Metal, one body each). - smooth: one Jacobi step of smo
- 62 `GpuOutline.h` Modeling library: GPU twin of the bevel ring vertices of 3D text and logos (Outline.h outlineRingVertex), one kernel body for Vulkan / GLES
- 62 `GpuSculpt.h` Modeling library: GPU twin of the sculpt dab (Sculpt.h sculptDab), Vulkan / GLES 3.1 / Metal from one body. One dispatch per dab, ping-pong
- 98 `GpuSdfField.h` Modeling library: GPU twin of the volume field program (SdfField.h), Vulkan / GLES 3.1 / Metal from one kernel body. One thread per lattice
- 79 `GpuTextureBake.h` Modeling library: GPU twins of the texture bake kernels in TextureBake.h (Vulkan / GLES 3.1 / Metal, one body each). - trace: bakeTraceTexel
- 110 `GpuVolumeMesh.h` Modeling library: GPU twin of volume surface extraction (volumeCsgGeometry in libraries/modeling/VolumeCsg.cpp), Vulkan / GLES 3.1 / Metal f

## Библиотеки для игр: 64 файлов, 4721 строк


### libraries/include/nemilib

- 2 `BehaviorTreaty.h` 
- 34 `Collections.h` Transient storage; persist gameplay queues through the host's state container.
- 20 `Objectives.h` Progress indexed like goals. Invalid input leaves progress unchanged.
- 13 `Presentation.h` 
- 14 `Rules.h` Pure predicates in declared order, with short-circuit evaluation.

### libraries/include/nemilib/animation

- 123 `AnimationHotReload.h` Host-managed AnimationGraph hot reload with last-good fallback. No global singleton, no mutation of simulation or compiled graph.
- 54 `AnimationMotionWarp.h` Presentation-space motion warping over a single non-looping clip. Calculates requested root deltas; NEVER moves authoritative ECS entities.
- 76 `LipSync.h` lip-sync: viseme tracks for talking faces (presentation only, float math). Two sources: - Audio: analyseSpeech splits mono PCM into frames,
- 54 `PhysicsRagdollBridge.h` Optional Box3D-backed ragdoll runtime. Build with NEMI_ENABLE_PHYSICS=ON. The fixed-step owner controls advance; presentation reads immutabl

### libraries/include/nemilib/app

- 44 `Session.h` 

### libraries/include/nemilib/bots

- 42 `NavLinks.h` nav-links: off-mesh links on top of any navigation mesh (engine/nav, bots/NavMesh.h, voxel paths): jumps, drops, ladders, climbs, doors and
- 52 `SensesPerception.h` Bridge stealth-senses perception (mechanics/Senses.h) into action-bot input (bots/ActionBotCommon.h). Senses decides WHAT an observer knows
- 33 `VolumeNav.h` volume-nav: navigation in free 3D space for flyers, ships, drones and swimmers. A bounded occupancy grid built from box obstacles (inflated

### libraries/include/nemilib/gameplay

- 22 `Feedback.h` Presentation state only: clear after rollback/seek. Dispatch only after simulation events are accepted.
- 22 `Saves.h` Run at load/import, before installing a state. Failure never modifies the live state. Engine nativeModules VERSION compatibility is separate
- 34 `Squads.h` 
- 3 `ThirdPersonCamera.h` follow-camera package entry point. The boom lives in the engine layer so LENS can share it.

### libraries/include/nemilib/mechanics

- 39 `BreakablesShatter.h` SHATTER D7 adapter: breakable objects (Breakables.h) as SHATTER destructibles. A breakable becomes a destructible with one chunk; damage kee
- 10 `Cinematic.h` cinematic-gameplay: authoritative, deterministic scene-flow policies. Time-scale domains (CinematicTime.h), QTE judging (CinematicQte.h), sc
- 87 `CityPolicy.h` city-policy: city-builder economy and politics. - Zoning: lots with zone type (residential, commercial, industrial, office) and density; dem
- 88 `ColonistRelations.h` colonist-relations: social layer for settlement-production colonists. - Family links (parent, child, sibling, partner) with symmetric storag
- 2 `Diplomacy.h` 
- 157 `EcsImpactQueueSystems.h` Deterministic ECS impact request/commit barrier for any game. Different motion/targeting systems enqueue impacts, while the host supplies ar
- 87 `HerdsTaming.h` herds-taming: group behaviour and taming for animals driven by survival-ecology (EcologyAnimals.h decides the state of single animals; this
- 92 `HeroMatch.h` hero-match: rules of team hero matches: draft, shop, recall, courier, kill credit, respawn. - Draft: a data sequence of (team, Pick|Ban) tur
- 124 `ItemAffixes.h` item-affixes: item generation and modification as data. - Affix pools: prefix/suffix, exclusive groups, tiers, weights, item-level gates, sl
- 67 `NarrativeCinematicBridge.h` Bridge narrative-graphs cue requests (NarrativeCues.h) into cinematic-gameplay scene commands (CinematicScene.h). Authoritative and determin
- 60 `NexusHeat.h` An optional binding to a reserved, zero-power pulse device. The owner supplies the event id, the network for this tick and an authorization
- 189 `SecretState.h` secret-state: hidden information for authoritative multiplayer (cards, fog-of-war objects, sealed bids, simultaneous orders). The server kee
- 58 `SpectraCueEcsAdapter.h` SpectraFX: optional read-only ECS adapter for CueScheduler. Native games of any game provide one render-pose resolver. Gameplay ECS never st
- 102 `SpectraEcsRenderPose.h` SpectraFX Stage 38 — read-only render-pose interpolation for ECS sources. Two committed-pose snapshots live ONLY in the presentation layer,
- 21 `SpectraFX.h` SpectraFX — Nemi's universal, native-project ECS presentation API. Include this in any native game module (any kind of game).
- 240 `SpectraGpuCaptureHost.h` SpectraFX Stage 41 — one-at-a-time, bounded GPU diagnostic captures. Runs ONLY on the native presentation Device owner thread. Never starts
- 96 `SpectraGpuCaptureMailbox.h` SpectraFX Stage 43 — UI-to-native-renderer capture request mailbox. No gfx::Device access, GPU handles, timers, threads or ECS mutations. Al
- 29 `SpectraGpuCueEcsAdapter.h` SpectraFX Stage 29 — read-only conversion of committed ECS SimEvents to GpuCueBridge one-shot requests. No ECS particle handles or game-spec
- 282 `SpectraGpuRecoveryHost.h` SpectraFX Stage 39 — host-owned recovery workflow for a native game. This lives in the native presentation integration layer, not gameplay E
- 76 `TacticsLevels.h` tactics-levels: multi-storey boards for turn tactics (buildings, rooftops, cliffs) on top of tactics-grid. A board is a stack of TacticsGrid
- 83 `TransitSchedules.h` transit-schedules: public transport and goods flows over a stop graph (buses, trams, metro, ferries, freight). - Lines: ordered stops with t
- 95 `UtilityNetworks.h` utility-networks: pressure-driven fluid networks and heat exchange between rooms, next to ColonyPower.h (electric and simple fluid balance)
- 90 `Watercraft.h` watercraft: boats, ships and aircraft flight models next to vehicle-controllers (ground vehicles) and NEREID water. - Hulls are assembled fr

### libraries/include/nemilib/mechanics/anatomy

- 250 `AnatomyEcs.h` anatomy-damage: optional shared ECS adapter over Simulation/World. Registers persistent v1 component ("anatomy.body") and queue ("anatomy.qu

### libraries/include/nemilib/mechanics/prestige

- 53 `Persistence.h` Save records for the prestige-layers package (NativeState bytes). BigFloat values are stored as their canonical text and must parse back to

### libraries/include/nemilib/mechanics/vehicle-fx

- 64 `TyreTrails.h` vehicle-fx: tyre marks. Each wheel leaves short segments while it slips (drift, wheel-spin, hard cornering); segments live a fixed time and
- 72 `VehicleLights.h` vehicle-fx: lamp channels of a vehicle for its look. Headlights / tail lamps, brake lamps that stay lit for a moment after hard deceleration

### libraries/include/nemilib/process

- 138 `ProcessOptimizer.h` Exact bounded enumeration of explicitly supplied resource alternatives. Cost is a caller-defined integer for the complete scenario horizon,
- 314 `ProcessSimulation.h` Isolated analytical scenario, never an authoritative live simulation world. All timestamps and durations use the same caller-selected intege
- 102 `ProcessValidation.h` Holdout is independent of the search's service seed domain. Demand is a fixed population with stochastic arrival displacement and peak compr

### libraries/include/nemilib/runtime

- 75 `DerivedKeys.h` derived-keys: caches for derived lookups of native modules that keep per-entity values in string-keyed maps (trigger variables "<prefix><id>
- 21 `NativeTrace.h` Host diagnostic adapter. State is NativeState-compatible; names come from the project's module registry. Never call while another thread mut

### libraries/include/nemilib/systems

- 161 `Calendar.h` world-calendar: a game clock made of simulation ticks. Days, minutes, weekdays, work shifts (overnight ones included), staggered work weeks,
- 10 `Configured.h` 
- 18 `Decisions.h` Facts must come from the authoritative calculation; this helper never reconstructs an approximate formula.
- 19 `Interactions.h` Deterministic menu order: descending priority then ascending action ID. Pure previews are advisory.
- 81 `WeatherTimeline.h` weather-timeline: weather for the look of a world (rain, wind gusts, wet ground, puddles) as a pure function of the simulation time. No stat

### libraries/include/nemilib/world

- 43 `CircuitSurfaceWiring.h` Native, read-only local wiring candidates. Explicit Wire entities remain the authority; proximity never silently adds or deletes a connectio
- 31 `EvolvePresets.h` 
- 44 `FracturePhysisBridge.h` Optional PHYSIS -> FRACTURE adapter, not a second environmental damage solver. Call after physis.nature_stress, before fracture.support. PHY
- 54 `GranularGameCorePlanetSoil.h` Optional GRANULAR -> canonical GameCore sphere edit at the serialized completed-tick barrier. The caller opts into the discrete volume polic
- 45 `MorphPlanetModelFrame.h` Strict native model-frame binding for planetary MORPH. No render or physics dependency; reuse the existing persistent GravityBinding units.
- 40 `PlanetCharacterGravityFrame.h` Canonical orientation for existing character/collision owners. No movement integration or additional gravity field; the caller owns heading
- 51 `PlanetGranularPhysicalFrame.h` Explicit native presentation/physics placement for planetary GRANULAR. No ECS state, no terrain mutation and no independent gravity solver.
- 93 `PlanetSnowTerrainPublication.h` Explicit body-local native owner publication for a derived snow surface. Reuse the host's EXISTING PlanetTerrainCollision per body, not a se
- 61 `PolarisHost.h` Runtime identity for one controlled pair per Scene, rebuilt with the Scene.
- 65 `ResonanceHost.h` On the CIRCUIT switch so deletion of the structural target can still release the switch. One receiver drives one dedicated switch.
