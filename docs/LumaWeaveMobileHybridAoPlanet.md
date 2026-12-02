# LumaWeave — exact planetary terrain producer

Base 18439576f8842df3c8532c27b99c7aac1691c041. Source implementation; QA deferred.

The existing PlanetRenderer exposes a bounded complete finite body preflight. It counts and covers all six finest cube-sphere face leaves (including actual render skirts), admits primitive/triangle limits, warms up to 24 missing leaf buffers per call, and checks real GPU buffer residency. Initial contract is one dry, atmosphere-free, non-vegetated surface body, <=100000 metre radius, no cave cuts, power-of-two grid beyond 16 samples, supported exact depth replay. No collision proxies or simplified SDF substitute. Unsupported worlds keep CDLOD.

An admitted automatic capture renders the actual full leaf VB/IB stream with no horizon/frustum omission or geomorph. Its raw descriptors use the same chunk-relative float positions and SphereViewFrame rotation/translation as the ordinary draw. The same Planet shader supplies a depth-equal three-attachment HDR replay with exact attenuated ambient diffuse, signed oct normal and original colour; direct, dynamic light, rim and specular remain outside the AO correction. Fog-covered, malformed and non-HDR pixels refuse the sideband. The audited no-depth-write sky callback is non-occluding. Pipeline tier fallback mismatch, missing GPU resources and concurrent ordinary opaque meshes refuse the certified replay. This is a finite exact route, not large-planet regional CDLOD/STRATA parity.

Changed GamePlanetRender.h/.cpp and GamePlanetShaders.h. The next stage wires explicit primary host admission and settings. This commit alone does not enable AO on planets. No tests run; verify native shader compilation, all six faces, depth/colour parity, float precision and resource retirement before acceptance.

## Native host and authoring

The next stage adds planetaryWorld=false to normalized renderLighting.hybridAo, Studio settings and the native client. Requires the author's certified=true, opaque mode, compatible software backend, no custom blanket certificate, no simultaneous reflection G-buffer, a bounded surface camera and complete prepared leaf buffers. The primary GameClient checks actual presentation objects, vegetation and cave callback ownership, then admits the remaining primitive budget. GameView refuses capture if fog is active, geometry placement/model loading is incomplete, or terrain flags change after source submission. A subsequent frame can retry the current revision. The renderer does not reuse history from the raw surface stream. Current diagnostics expose planetaryCoverage for a published planetary capture, separate from actual consumption.

No default renderer or simulation change when AO is off. Initial domain is deliberately narrow; multiple bodies, oceans/atmosphere, planet forests, planet cave cuts, orbital zoom, region-based planet LOD and Studio's separate native viewport remain outside the certificate. Real Metal/Vulkan replay, image/lobe parity and bounded warmup tests remain pending. No new test execution.

## Publication order hardening

For an AO view, planet terrain submission happens after ground FX and cell flag publication, so the exact VB/IB records and ordinary draw never borrow the invalidated pre-edit chunk generation. An edit refuses that view until the new leaves are available. Missing object types refuse AO without suppressing ordinary appearance fallback. The certified depthless background queues before depth-writing opaque draws. A failed custom receiver replay publishes neither a diffuse correction nor a partial shared surface G-buffer. The explicit GLSL MRT output locations match the Metal attachment indices. These are source changes only; device compilation and numerical acceptance remain deferred.
