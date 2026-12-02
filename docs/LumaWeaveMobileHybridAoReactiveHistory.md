# LumaWeave — conservative reactive history source proof

Base: 076b903abaef9738b7258dd6bdb1a49fe449455b. Feature stage; tests deferred. The capture now optionally tracks exact ordered rigid model sources in a separate bounded per-domain history map. It computes a conservative world-space interval of the primitive's real immutable bind bounds, expanded by an explicitly supplied AO ray-support/temporal tolerance halo. Old and new bounds of changed, added, removed or reordered records are invalidated. Unversioned normal/material identities are conservatively reactive each frame. Up to eight boxes are retained in the current snapshot; overflow merges into a larger invalidation zone, never truncates. Source/epoch discontinuities seed a new history revision, separate from the real geometry/TLAS revision. Unproved bounds, raw/custom streams, deformed GPU poses, alpha and partial coverage invalidate the reactive certificate without refusing the otherwise valid raw AO view.

This first proof intentionally excludes skinned/morph/baked/compute vertices, whose ordinary approximate culling bounds are not a certificate. No geometry is synthesized or changed. The new snapshot field is not consumed until the following temporal shader/host stage. No tests run, no main merge.

## Temporal compute consumption

The optional reactiveGeometryCertified temporal mode is camera-only reprojection outside the proof's dirty world-space boxes. The new independent history revision is used only for this mode, never for geometry cache reuse. It still requires adjacent successfully consumed views, equal policy/epoch/dimensions, the same software trace source, and current receiver/evidence validation. Seed frames have no prior sequence.

The existing temporal compute uniform ABI is extended from 112 to 368 bytes (eight lo/hi vec4 pairs). Both GLSL and MSL reject current receiver positions and matched previous positions inside dirty support. Affected receivers use current evidence and seed age=1; unaffected ones can accumulate normally. Work admission charges two membership checks per box in addition to prior temporal work. Overflow was already conservatively merged by capture, never omitted. No extra storage binding, GPU allocation or CPU readback. The original static/motion modes use zero boxes; a reactive request cannot silently enter the independent motion path. Host wiring follows. No tests run.

## Native scene host

The deferred renderer snapshot must match the pending renderer world/sequence and halo (including finite AO ray support, bias/epsilon, numerical padding, boundary slack and temporal position tolerance). The new independent history revision is used only for the temporal comparison, never for geometry cache reuse. A missing reactive proof falls back to the existing exact static proof or raw AO. SceneAoController creates a provisional reactive request only when temporal is admitted and reactiveTemporal is set; default remains false. LumaHost verifies that the request and actual capture tracking agree. The current-view software BVH still has to publish successfully; no bypass of trace coverage or geometry revision checks. Schema/Studio authoring and diagnostics follow. No tests run.

## Authoring and diagnostics

The normalized renderLighting.hybridAo schema, Studio web controls and native
host expose reactiveTemporal=false by default, effective only with temporal
enabled. No existing project changes mode automatically. Primary GameClient
diagnostics expose reactiveHistoryRevision and reactiveBoxes; the Studio
status reports the number of submitted boxes when temporal is consumed. The
box count is a proof workload, not a measured number of filtered pixels.
The existing lighting skill and stage index document the new limits. This
stage did not execute compiler, shader, CPU or real-device tests. The
remaining feature work is authoritative bounds/motion for arbitrary GPU
deformations and automatic hardware ray-query parity, plus wider planetary
producer domains. Final feature acceptance must compile all accumulated
changes and exercise these separate gates before main merge.
