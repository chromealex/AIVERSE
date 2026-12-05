# Soft Body Lab · Medical SDK 1.3.0

Branch feature/medical_sdk. Base 861618ecc3e9db5511a51dfb09be013d2428633a after syncing origin/main. Registration 4867a45dc71c822745b9ce172fead846e99d5658. Tested implementation 1968374043ec3008371e03dac0bd4664ee26c0a7. The optional SDK uses Cloth's presentation XPBD and Box3D manifold queries without enabling the world adapter in the base engine.

## Acceptance

- 7.1. Cloth now projects edge and tetrahedral constraints with lumped masses, base pins, a sphere probe and nonlocal particle self-contact. Both 48 and 384 tetrahedra ran for 120 steps at 120 Hz. CPU peak volume drifts were 0.859684% and 0.534046%, peak speeds 0.104697 and 0.0322707 m/s. Minimum signed local volume ratios 0.863751 and 0.646241. Maximum position differences against Metal were 0.000039 and 0.0000343 mm. The two fixed resolutions do not transfer state. No continuous surface collision guarantee.
- 7.2. Two independently editable layers with density, elasticity, damping, fiber direction, stiffness ratio and shape recovery. Repeated CPU runs matched exactly and changing the upper modulus changed the response. The same press gave 8.936 and 1.739 N across resolutions. Compare curves only at fixed resolution. These are illustrative model estimates.
- 7.3. Tested the simulator first, including write rejection, missing watchdog, timeout, link loss, clamping and explicit rearming. Then tested real right Smartgloves II input without suit or left glove. The Rokoko service occupied 14043, so Studio streams to loopback UDP 14053. LZ4 frames gave 61/61 tracked samples over two seconds, 7.26833–33.835 degrees, identical replay. Raw packets were discarded. This is a bounded recording of index flexion. A separate actuator with an independent watchdog is required for physical force, vibration and shutdown verification. The roadmap keeps HAPTIC in progress for that bench test. No physical actuator was driven.

## Verification and distribution

See docs/evidence/medical-soft-body-mac.json, docs/evidence/medical-soft-body-mac.log.txt and docs/evidence/medical-soft-body-host.txt. After development the initial cached build required CMake regeneration. Focused suite 9/9. Filtered regression 33/33 native, 320/320 web, 55 Python Studio tests with one skip. MCP registry matched both with and without the plugin. Base web assets exclude medical panels. Native WKWebView loaded the packaged extension with a dev harness, minimum control gap 8 CSS px across five tabs at 1180, 300 and 240 px. Chrome preview with the installed extension and native MCP used a demo load. The local site build generated 747 pages and passed all nine locale checks. No site deployment. Mac arm64 only, no other platform claims.

https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.3.0 targets the tested commit. ZIP 7786769 bytes, SHA-256 e6cf80c985389a912acce5047ca1e3ca6c4b16b8edffff1ed70a7c8b703a1302. Ad hoc signed without notarization. The previous manager from 6edcb2851 found 1.3.0 on GitHub, verified the download, updated an isolated 1.2.0 installation and removed it. Latest remains v3.2.0.

Next steps are physical actuator acceptance on a suitable bench and stage 8 virtual patient work. MAIN owns the merged-tree Mac quick gate, squash and site deployment. No changes to main.

## Implementation paths
- CMakeLists.txt
- apps/editor/core/AnatomyAtlasOps.cpp
- apps/studio-web/src/medical-sdk/SoftBodyLab.css
- apps/studio-web/src/medical-sdk/SoftBodyLab.tsx
- apps/studio-web/src/medical-sdk/entry.tsx
- apps/studio-web/tests/softBodyLab.tsx
- docs/agent-handoffs/medical-soft-body.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-physics-medical-soft-body.json
- docs/devlog/media/2026-12-03-physics-medical-soft-body/sample.png
- docs/devlog/systems.json
- docs/evidence/medical-soft-body-host.txt
- docs/features/haptic.json
- docs/features/tissue-materials.json
- docs/features/tissue.json
- docs/handoff/studio-html5/medical-soft-body.md
- docs/medical-sdk-plan.md
- docs/medical-sdk-plugin.md
- docs/medical-soft-body.md
- engine/cloth/CMakeLists.txt
- engine/cloth/Cloth.cpp
- engine/cloth/Volume.cpp
- engine/cloth/Volume.h
- engine/cloth/VolumeMetal.h.in
- engine/cloth/VolumeStep.inc
- engine/cloth/VolumeTypes.inc
- engine/cloth/Xpbd.h
- engine/physics/CMakeLists.txt
- skills/visuals/aiverse-modeling/SKILL.md
- tests/modeling/anatomy_atlas_mcp.py
- tests/modeling/soft_body.cpp
- tools/medical-sdk/Haptic.cpp
- tools/medical-sdk/LZ4-LICENSE
- tools/medical-sdk/SoftBody.cpp
- tools/medical-sdk/SoftBody.h
- tools/medical-sdk/catalog.json
- tools/medical-sdk/package.py
