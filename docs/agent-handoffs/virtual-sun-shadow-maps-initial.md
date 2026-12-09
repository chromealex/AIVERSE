# Virtual sun shadow maps — initial delivery record, 2026-12-06

Owner: render. Branch: `feature/virtual-sun-shadow-maps`. Base main: `27dae8195f409c3747f4b013b44a7ebf23071472`. Planning commit: `32043cd0f1594337bb81a6d6183f3b2148709a9b`.

## Scope and implementation status

Owner request: adapt directional sun-shadow resolution to the visible receivers, targeting <= 0.02 m/texel at 50 m and <= 0.06 m/texel at 400 m on 1920x1080. Preserve the existing receiver-plane slope bound and PCF; point/spot/area and ray-traced sun shadows are out of scope. Roadmap, feature-policy registration and pending manifest are committed; runtime changes are **not implemented** in this checkpoint.

## Source findings and design decisions (to be validated)

- Renderer3D::computeShadowMatrix fits and snaps a conventional shadow frustum; the far pass uses texture slot 24, a second depth target and a separate sampled transform. The slope test explicitly checks Vulkan-only GLSL far-cascade support. Do not claim a far cascade on GLES/WebGL where that shader path is absent, or fork those shader sources. Reconcile this existing limitation with the requested fallback; retain the current near path on unsupported devices.
- Reuse gfx::VirtualPageKey, VirtualTexturePageCache, VirtualTexturePageTable and VirtualTextureFeedbackDecoder/encoder; no duplicate mapping or eviction system. TextureResidentStreamer and TextureMipResidency reject renderTarget textures, and VirtualTextureStreamer stages uploaded color pages. Render-generated depth needs an RHI depth atlas and render completion adapter, not CPU pixel uploads through those classes.
- Stable sun-space lattice, 128x128 interior texels/page, 128x128 virtual pages per clip level. Candidate base texel 15/2048 m, doubling per level. 50 m fits within the 60 m half-width finest level; 400 m fits within the 480 m half-width level 3 (0.05859375 m/texel). Select the level using actual receiver footprint, coverage and a maximum distance-dependent error bound. These are geometric design calculations, not measured visual quality.
- Toroidal feedback keys use absolute signed light-space page coordinates wrapped to 128; immutable window/epoch per feedback submission. Recycle outgoing aliases only after outstanding writes/readers are ordered or fenced. Pan without changing stable light axes or depth normalization must preserve overlapping pages. Sun-direction/depth-encoding changes invalidate cached content; static identity/revision and both old/new caster bounds must participate in invalidation. Unsupported/incomplete custom caster sources require a conservative dirty or conventional fallback.
- Request visible receiver pages using depth feedback, with filter support/dilation and stable prioritization; do not mark the entire frustum blindly. Reuse shared page table, publish mappings only after successful render and ordering. Reserve an explicit bounded physical pool; measure demand before finalizing atlas size. For example, 150,000 square metres of flat sun-projected campus at 0.05859375 m/texel can need roughly 43.7 million depth texels before page rounding/guard regions, so a 4096 atlas cannot be assumed sufficient.
- Filter taps must resolve across virtual page boundaries (or a proved gutter width), never sample an unrelated adjacent physical tile. Keep a conventional/coarser valid fallback for missing pages; no silent light leaks. Preserve slope bound, alpha-tested casters, STRATA/LOD, custom terrain and multi-camera isolation; do not alter experimental ICB defaults.
- Integrate High/Medium/Low in the existing QualityGovernor and game lighting configuration, not a second governor. Bench's established keys: sunShadowCascade (radius in metres), sunShadowCascadeSize, sunShadowCascadeRefresh. Need to implement and document the VSM switch, not advertise it yet.
- Stats: physical capacity/bytes/residency, actual rendered pages and misses; distinguish pending/invalid/stale feedback from resident hits. Reuse existing timing router and Studio shadow debug owner; check existing MCP stats operation before exposing a read extension.

## Acceptance and evidence

All tests and captures **NOT RUN**: no Mac renderer/build execution in this repository API session. No performance or platform PASS. No merge or release publication. The Cooper Camden SDK scene is the acceptance reference: export level 2 via its existing site_scene.py; 1920x1080 fixed cameras campus (300,276,430,60,0), building (300,282,150,55,20), room (333,305,32,48,0). Compare with the existing 4096 near-map High path; record unscaled 100% crops, actual GPU router timings after warm-up, fixed-camera zero/near-zero rendered pages, pan/zoom cache behavior and bounded pool bytes. Run the existing shadow/slope, museum and TerraWeave render CTests and the merged-tree Mac quick gate; keep evidence and manifests current. Do not publish a devlog success without real captures.

## Changed paths

- docs/devlog/systems.json (render roadmap in-progress)
- docs/agents/feature-policy.json (feature-to-roadmap mapping)
- docs/features/virtual-sun-shadow-maps.json (pending feature manifest)
- docs/agent-handoffs/virtual-sun-shadow-maps-initial.md (this record)

Next: implement and unit-test CPU clipmap geometry/addressing with existing virtual texture primitives, then a depth-atlas render adapter and frame feedback/caster invalidation before enabling shader sampling. Follow the mandatory separate stage handoff and feature evidence gates.
