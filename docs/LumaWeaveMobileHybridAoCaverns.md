# LumaWeave — current Caverns regional source integration

Base 462457dd7b41a931dd9ed9733ed067496a633b54. Features first; QA deferred, no main merge.

HybridAoReceiverRegion supports an optional strict Y interval in addition to the X/Z window. Receiver and composite uniform ABIs are 144/160 bytes respectively. Both shaders mask all three dimensions when vertical bounds are present. No native RT or temporal reuse of a partial receiver region.

CaveClientVisualHost records the actual streaming lattice span and center, invalidating the span on a failed beforeRender update. Its new region factory makes a receiver box centered on the current cave cell. Every touching 3D lattice cell must have a current source epoch and residency ACK, including explicitly empty tombstones. The required cell count is bounded at 1024. The entire committed catalog must match the current generator/source revision and lattice. Pending staged groups, worker/retire transitions, chart/rim previews and STRATA-enabled cave owners refuse.

CaveShardGpuHost compares each catalog shard's current revision and nonempty source count with the actual active GPU owner. GeometryScene verifies all exact rigid one-primitive models, valid VB/IB, no warnings/proxies/LOD or deformation. An eligible AO view submits the same active stitched visual models via the existing exact placement draw, not collision geometry, no duplicate render and no new upload. Ordinary cave rendering remains unchanged otherwise. A mismatch rejects capture. This stage provides the producer contract; the next connects GameClient authoring/admission.

Scope remains the native client/hosted Play visual owner, not the Studio chart/rim terrain integration, STRATA cave cuts or planetary cave charts. Terrain/custom producers must still certify their own capture. No authoritative physics/nav writes, SDF approximation or change to gameplay. No tests run; need actual source-vs-published shard parity, mixed LOD, empty cells, edits/retirement and GPU receiver-box boundary checks. No claim of production acceptance.

## GameClient authoring and admission

The next stage wires the producer to the primary GameClient (including hosted
Play). Use the existing explicit certified=true and regionalWorld=true
settings with opaque alpha, no custom certification. regionHalfExtent
sets the X/Z half extent; regionHalfHeight adds an integer 1..4096 m vertical
half extent (default 8). The region is centered on the current cave streaming
lattice cell, not a guessed surface altitude. WorldScene and cave owners
must prove the same current region. WorldScene reports its actual primitive
count; the cave preflight receives the remaining allowance after world and
game objects. A fully resident static WorldScene can satisfy the cave region
without the partial-world manifest declaration; a partially resident world
still needs the declared bounds and halo residency. All final capture and
triangle/geometry/trace budgets remain mandatory.

GameClient exposes receiverYBounded and receiverYBounds in its current
primary-frame diagnostics. Studio authoring exposes the validated half
height; old projects normalize to the existing defaults. Planet and Studio
chart/rim, STRATA cave geometry, temporal of partial regions, and native
RT remain outside this initial contract. No tests run; no merge.
