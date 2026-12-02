# LumaWeave: shared object-local software BLAS / instanced TLAS

Base: 8febdbc9. This stage extends the persistent regional AO hierarchy with explicit unique object-local geometry and transformed instances. Rigid motion and regional rebasing update only TLAS leaves, inverse transform records and top-level bounds; they do not gather or rebuild unchanged BLAS triangles.

## Host API and invariants

- Existing Renderer3D::setOpaqueAoGpuGeometryProvider / LumaHost::configureMobileRendererGpuAoPbr entry points remain. HybridAoGpuGeometrySnapshot::chunks identifies unique immutable geometry revisions within sourceId. Populate snapshot.instances with HybridAoGpuInstance{id, geometryId, spatialKey, world}. The world matrix is affine column-major object-local to world. geometryId references exactly one chunk in the current snapshot; many instances may share it. Nonzero instance IDs must be unique. Each enumerated chunk must be referenced. A chunk's indexed sources and their transforms now describe object-local geometry; BLAS gather origin is zero. Empty chunk.sources requests the exact resident revision. A missing BLAS, inconsistent extent, stale revision, or incomplete scene rejects the view.
- Set arenaTriangles, arenaNodes and arenaInstances. Instance mode is selected by a nonempty instances list and nonzero arenaInstances; flat and ordinary regional modes remain unchanged. The two regional modes cannot share a live arena configuration. Node capacity must include unique BLAS nodes plus 2*activeInstances-1 TLAS nodes per live generation; record capacity must cover all pinned instance generations (64 bytes per record). At most 1024 active instances, 1024 unique chunks, 65536 record slots, 2048 resident chunk versions and 64 top allocations. Existing triangle/node limits remain. SourceOrder regional build only. These are admission limits, not GPU benchmarks.
- Provider retains authoritative geometry coverage and two-sided opaque material certification. Do not equate the camera-visible set with the AO occluder region. Increment chunk geometryRevision only when the actual object-local geometry/semantics changes (including evaluated deformation); increment certificate.geometryRevision for transform, membership, origin or semantics changes. Identical asset revisions share geometry only when their vertex/index content and local coordinate frame are identical. Per-instance skin/morph geometry with different poses requires separate geometry identity or revision. Static local assets can be retained across motion and origin changes. Existing world-baked regional chunks can be represented as appropriate identity/transformed instances by the provider, not implicitly mixed in the same list.

## GPU data and trace

- HybridAoGpuInstanceRecord is 64 bytes: three float4 inverse affine rows and metrics (conservative inverse linear Frobenius norm plus valid marker). Instance leaf remains a 48-byte node; links.y=0xffffffff, links.x=record index, links.z=absolute BLAS root. The CPU prepares the inverse of the rounded forward affine matrix used by the GPU. Translation is rebased against snapshot.origin. Singular, non-affine, excessive norm/scale or ill-conditioned transforms reject before geometry mutation (forward/inverse Frobenius norm <=128, product <=256). Negative determinant, nonuniform scaling and shear are supported within these limits; numerical certificates still must cover actual float arithmetic.
- New GPU instance-leaf kernel transforms all eight local BLAS root corners to regional coordinates. Invalid local bounds/coordinates propagate invalid TLAS bounds. Independent leaves reference shared pinned BLAS roots, then the existing top-level GPU union kernel builds the upper tree. Instance rows are encoded in batches of 16 with bounded uniform payload. Leaf/node and inverse record ranges are versioned and retired together; unchanged exact scene signatures reuse prior TLAS and BLAS. The owner pins all selected BLAS before allocation/eviction and never overwrites an in-flight generation. Partial encoding holds reservations until completion; uncertain fence/device health quarantines the arena.
- Separate instanced trace shader (Metal and Vulkan source) binds a fifth storage buffer. Traverse TLAS in regional coordinates; descend into one object-local BLAS at a time using inverse-transformed ray origin and direction. Do NOT normalize the local direction: intersection parameter t remains the original world-ray parameter under affine transforms. On BLAS stack completion, restore the regional ray before visiting pending TLAS nodes. Parallel threshold scales by local direction length and local plane error by conservative inverse norm. The existing world distance interval, barycentric guard, visit cap and fail-closed semantics remain. Host boundsPadding must cover both local and regional AABB arithmetic, transformed geometry error and inverse/forward mismatch; distanceError and barycentric/parallel guards must cover the full transformed intersection. Out-of-range transformed rays and invalid records yield unknown, not a miss.
- Instanced geometry uses historySource=5. Work admission uses 24 logical units per visit instead of 10 for ordinary software AO. Instance leaf build is charged 32 logical units per instance plus top reduction work. Geometry allocation accounting includes the 64-byte record arena along with triangles/nodes and the other publication owners. These logical charges are not measured GPU cycles. hybridAoRegionalStats exposes activeInstances and occupiedInstances; activeTriangles counts unique BLAS triangles, not expanded instance triangle counts.

## Changed files

- engine/render/LumaWeaveHybridAoInstanceAbi.h: affine inverse and ABI.
- engine/render/LumaWeaveHybridAoInstanceBuild.h: checked GPU transformed leaf/record generation.
- engine/render/LumaWeaveHybridAoGpuBuild.h: instance descriptors and record arena capacity.
- engine/render/LumaWeaveHybridAoRegionalOwner.h: shared local BLAS cache, instanced TLAS lifecycle and budget.
- engine/render/LumaWeaveHybridAoGpuGeometryOwner.h: flat mode admission.
- engine/render/LumaWeaveHybridAoSoftwareTrace.h, LumaWeaveHybridAoSoftwareOwner.h, LumaWeaveHybridAoOwner.h: transformed-ray pipeline, resource bindings and work admission.
- engine/render/LumaWeaveHybridAoTemporal.h: distinct history domain.
- engine/render/LumaWeavePostProcess.h: renderer routing and admission.
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp: extend registered CPU/recording-RHI tests for shared BLAS, unchanged and transform-only publication, rebase, dirty shared geometry, record exhaustion, invalid descriptors, partial failure, fence safety, trace buffer binding and affine parameter preservation.

## Verification

Independent JavaScript numerical model of the committed cofactor/float inverse passed 10000 deterministic affine cases (rotation, mirror, nonuniform scale, shear and rebase), 40000 ray parameter checks and 80000 transformed AABB interior-point checks. Five invalid transform cases were rejected. Maximum inverse residual in that model was approximately 1.65e-7; maximum ray-coordinate residual approximately 3.06e-6 for the tested bounded inputs. This is a CPU arithmetic model, not a GPU execution, shader compiler result, or the registered C++ test. GitHub source/diff inspected. Repository checkout, full C++ build, CTest, real Metal/Vulkan shader compilation and GPU parity/performance have not been run in this session.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Regional Morton ordering and per-chunk permutation refit, adaptive top-level spatial ordering/refit, allocator fragmentation/compaction policy and larger-world rebasing.
- Actual automatic ECS/renderer source collection, STRATA and VIVID integration, storage-bindable Vulkan geometry staging, material-aware alpha/transmission and GLES remain open.
- Real GPU acceptance: affine/mirrored/nonuniform/sheared instance hit distance and nearest-hit parity, invalid bound propagation, frame/viewport lifetime, shared moving/deforming geometry, memory pressure and timings. Validate against current main before any merge.
- No main merge, feature-ready claim or skill catalog/schema change in this stage.
