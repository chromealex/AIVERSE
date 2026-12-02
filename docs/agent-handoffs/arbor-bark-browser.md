# Arbor apple bark browser sample

Stage fa41b8081 uses the three texture slots from the Terra apple bark material in the generated apple gallery glTF. The browser patch covers 30 × 45 mm. Its 512² colour and 256² normal and signed height maps are original pixel crops. The height range is ±0.74 mm.

Build the six shipping files with Pillow installed:

    python3 demos/arbor-bark/web/build.py /path/to/apple/gallery/scene.gltf /path/to/web-demos/arbor-bark

A local HTTP cold visit and repeat visit in Chrome WebGL2 displayed the first frame in 230 and 43 ms. Disabling height or normals changed 83.277% and 81.678% of tested pixels by more than two codes. The 107-entry devlog and feature validator each reported zero errors. See docs/evidence/arbor-bark-specimens/browser-surface.json and browser-surface.jpg. The bilingual article shows native plant captures, while the browser sample isolates the substrate. Live Pages verification follows the main publication.
