# Museum desktop and Web delivery

Full museum walk using the native renderer and existing scene data. Mac Apple Silicon, Windows x64, and WebGL2 are the delivery targets. Separate the full interactive Web build from the looping homepage video. Web browser walk, daylight presets and exhibit interaction need verification before publication.

Museum MACRO integration in progress for the live oak, meadow grass, planter and outdoor ground. Use the existing native material importer and automatic detail selection.

At stage 0ab0eb12a, native macOS Metal captures and frame counters showed oak
bark and grass at MACRO 2 and the planter at MACRO 3. Draw counts, camera
positions and the empty import warning lists are in
docs/evidence/museum-macro-metal.json. The oak leaf cutout retained its base
draw in the oak capture. The packaged full walk reached its first interactive
frame in 55.214 seconds before changing the spawn warm-up condition.
A first desktop Chrome run with the unmodified desktop graphics budgets
lost its WebGL context during warmup; the subsequent browser build retains
all exhibits with smaller GI and streaming budgets. Windows verification
runs on the branch. Neither test establishes publication readiness.

At 2ad612c07 the planter matches relief, pigment and roughness in a 3.125 cm tile.
The clean-tree binding and native report check is recorded in
docs/evidence/museum-macro-final-materials.json. The macOS walk before and
after allowing already-composed spawn frames to be presented took 55.214 s
and 24.699 s on this M3 Ultra. These are individual launches.
The complete museum reached the warm-up on WebGL2; Chrome's long first shader
compilation consumed the offline GI convergence deadline. The interactive
host can draw while GI converges, so it now requests asynchronous convergence.

Final Mac package with the complete soil material and revised interactive GI
reached the first walking frame at 25.74 s, then 13.25 s on the repeat launch
(M3 Ultra, native Metal). Both reports completed. The standalone landing
prototype uses two real eight-second Metal captures of the atrium. Chrome
verified the background loop crossing its endpoint, modal playback, resume,
and reduced-motion pause. The website player loads independently on demand.

### MACRO and downloadable museum, revision 9cfc1264e402bb3dc429fb15aa7a8b02de1a5e5b

The material verifier checked the packaged scene and Metal frames on Apple M3 Ultra.
The tree bark and all nine authored grass patches have the MACRO binding. Close-ups
exercised tier 2 on bark and grass and tier 3 on planter soil. See
`docs/evidence/museum-macro-platforms-9cfc1264e.json` and
`docs/evidence/museum-macro-captures.jpg`.

The WebGL2 player fetched zero exhibit chunks at the atrium and completed 38
chunks for seven exhibit files when approaching the range. Chrome on this Mac
reached the walking frame in 63.708 seconds cold and 53.713 seconds warm on
localhost. The standalone WebGL test passed two context-loss cycles. The export
entry point is `demos/museum/stage_website.py`, taking the built player directory,
site output directory, --mac archive and optional --windows archive.
Windows packaging and the merged-tree Mac quick gate require separate evidence.

Oak bark follow-up: compare a side view at trunk height before and after calibrating the bark texture density.

Oak bark correction, e292cd916 (following cd63d6abd). The earlier detail camera
was 3.5 cm from a basal root. The shared bark UV now repeats seven times around
the mature trunk and 1.6 times per source axial unit. The height binding inherits
that transform. An independently transformed height binding failed validation
on cd63d6abd, which is recorded in its negative test receipt. After correction,
Metal again records oak tier 2. See docs/evidence/museum-oak-density-metal-final.json
and docs/evidence/museum-oak-trunk-comparison.jpg (same lateral camera and light).
The local Apple Silicon archive passed unzip integrity after the material update.

Museum gallery visual review, 2026-12-03. Geometry stage 4f48c8d26 closes
the railing ends and smooths ceiling materials. Stage
6df98d998c4b098f4df74d585b859006563318d5 restores source iris fibre detail
for Ada and Taro, updates the roof, doorway residency, emitter radius, GI
probe placement, macro specimens and the homepage loop. Matched native Metal
captures and measurements are in docs/evidence/museum-review-20261203.
The material baker regression test command and its output are recorded in
materials-test.json in that directory. The native showcase decodes to 1800
frames at 1280x720. The updated Windows archive has no Windows runtime
verification in this stage. Integration still requires resolving PR #289
against main and running the combined-tree gates.

Specimen and exhibit cut, fd038c9723ed9f886cb9b8f5a757fc38bd97f8e3. The oak midrib uses a separate opaque primitive sharing the surface boundary with the lamina. On Metal, 240 oak and 192 meadow-blade exposures follow the same point source across each subject. Adjacent downsampled grayscale mean absolute differences peak at 0.69 and 1.65 respectively (0–255). Nine low soil relief tiles and a higher camera angle fill the soil frame. Offline renderbench tours now initialize the display exhibits. The capture log reported three resident weapons and frame inspection confirmed all three on the counter. The v2 film and both homepage encodes decoded to 2136 frames (89 seconds at 24 fps). See docs/evidence/museum-review-20261203/gallery-edit.json and macro-display-cut.jpg. Two feature manifests pass structural validation. Public deployment and platform integration gates are separate.

Atrium location reshoot 57dd3233b92803553e47dc71ef4c478a658f47d6. All three shots run in the full museum scene, moving from the tree or planter rim into a close-up. The leaf attaches to an oak shoot and both foliage materials receive an animated forward point source through their subsurface shading. On native Metal the three takes recorded 318, 273 and 186 frames including their leads. The macro edit contains 686 frames. Both homepage encodes and the full film decoded to 2270 frames at 24 fps. See docs/evidence/museum-review-20261203/atrium-macro-tour.json, atrium-macro-tour.jpg and gallery-edit.json. The native capture sources are on KINGSTON in AIVERSE-builds/museum-desktop-web/museum-gallery-film/atrium-in-place/production. The earlier merged-tree quick run on 1e22d1990 failed geometry_clipmap_masked and skill_audit. This stage verifies the native capture and video deliverables, not main acceptance.

Opening camera retake 4e256df0031cbf01e4c83a87da9eef775bf22ae9. Native Metal recorded the closing and opening shots as one camera tour. The site loop joins adjacent source frames 131 and 132. Minimum continuous camera clearance against the oriented bounds of the welcome sign, frame and stand increased from zero to 1.650 m. The master and both homepage encodes decoded to 2270 frames. Tour positions are in docs/evidence/museum-review-20261203/gallery-edit.json. The v4 master and the five-second opening are on KINGSTON in museum-gallery-film.

Continuous museum camera stage 2c8f6df466f5de433915fa40613f7f7f6a03eb91. The native CameraTour test (tests/render/CameraTour.cpp linked against the Kingston Release engine) passed the existing endpoint and cut checks and the new nonzero shared-velocity regression. The all-tests cache did not define the standalone camera test target, so the same test source was compiled and executed directly. The museum tour generator selects continuous motion on all 21 default exhibit shots. The 16-shot site cut was rerendered on Metal. Each delivered adjacent camera sample within each shot moves, as does the loop join (0.01566 m between frames). Sampled clearance to the welcome sign exceeds 1.65 m. The master and both homepage encodes decoded to 2270 frames. FFmpeg freezedetect at −55 dB with a 0.16-second minimum reported no freezes. See docs/evidence/museum-review-20261203/gallery-camera-motion.json and gallery-edit.json. The v5 master and macro cut are on KINGSTON in museum-gallery-film.

Half-speed website film 389b708e327c65ef4685610449d7848d49ae0d46. The native Metal reshoot follows all 16 previous camera paths at half speed, with the macro lamp traversal slowed to match. The master and both homepage encodes decode to 4540 frames at 24 fps. Every second camera sample matches its previous-cut position within 0.00002 m. No adjacent master frames have equal decoded checksums. Perceptual freeze detection flagged low-motion intervals in the dark room. Loop displacement is 0.00781 m and sampled welcome-sign clearance is 1.65 m. Evidence is in docs/evidence/museum-review-20261203/gallery-camera-motion.json and gallery-edit.json. The v6 master and production scripts are on KINGSTON in museum-gallery-film. Public site deployment and main integration remain pending.
