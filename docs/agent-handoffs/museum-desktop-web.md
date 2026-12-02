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
