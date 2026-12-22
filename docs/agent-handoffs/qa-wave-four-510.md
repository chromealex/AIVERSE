# 5.1.0 publication checks

The [inventory and first deployment procedure](release-510-publication.md)
links each publishing dimension to its reviewed article. No release, live
upload, tag, branch push or main integration was performed.

## Assembled site

- 6e38fb08823cd468deb6f122f035a7157ff4796f integrated Studio publications.
- 92570c2027a777c3a115b868599ab5f93818578f added sprite media and the digest.
- 2e062fb5ca859cc6298202694854b7ade94a994a integrated network articles.
- 99e6ca9dee543b6f30df9d3208184c8503b4bcc4 integrated ecology and completed
  the combined site. All publication source and demo checks used this tree.
- 0760664702dd682b4897bd459c451ded1b867069 added ecology evidence.
- cfdb52f16d3f31b64c0e364edbae9e5fa8908d2a rechecked four historical
  network job logs and added missing dependency and roadmap links.
- e06d3d33d65524bd7a45fab541896f1e11427010 refreshed the remaining
  sprite, vegetation, SIMD and MIMIC checks. All 30 publication manifests
  passed tools/agents/check_feature.py --ready in three groups of ten.

## Results and limitations

See docs/evidence/pub4-*-99e6ca9dee.json for argv, git revision and
digests. The build directory variables are described in [wave three](qa-wave-three-510.md).
The web and portal reports use Q/p4 for the two demo roots, Playwright
installation and local site. EMSDK selects the pinned 6.0.13 SDK.

The [combined package](../evidence/pub4-web-99e6ca9dee.log.txt) passed
cold and repeat visits, mobile emulation and English and Russian controls.
One local ecology trial at 80 ms latency and 20 Mbps took 425 ms cold and
97 ms cached to reach the first confirmed input. These are individual samples.
The optional mobile sky check initially skipped without a fixture. A run
against the distinct night demo timed out waiting for the mobile canvas.
[The complete repeat](../evidence/pub4-portal-99e6ca9dee.log.txt) built
the intended mobile fixture and passed all 12 tests, plus four actual
system-page modal interactions. A second build in a separate output
directory reproduced all five pinned demo digests.

[Sprite and CCD](../evidence/pub4-sprite-99e6ca9dee.log.txt) passed
nine cases and dense guard measurements. [Mac](../evidence/pub4-mac-99e6ca9dee.log.txt)
passed ten CTests plus MCP. [Ecology](../evidence/pub4-eco-99e6ca9dee.log.txt)
and [Metal foliage](../evidence/pub4-bench-99e6ca9dee.log.txt) exercised
history, persistence, release of grass sites, plant preview and wind.
The [SIMD](../evidence/pub4-simd-99e6ca9dee.log.txt) repeat included
native, WebAssembly and compiler checks. The [MIMIC](../evidence/pub4-mimic-99e6ca9dee.log.txt)
repeat used prerecorded ASL only. The desktop and platform reports
rechecked prior CI logs and do not claim new hosted builds.

Next verify the Workshop and TRANSMUTE reports on this candidate. Confirm
remaining release scope and physical camera separately. No merged-tree Mac
quick run for this branch. Run it before integration.
