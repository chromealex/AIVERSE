# Terrain geometry clipmap in a browser

Stage 5f464ce86 compiles engine/render/GeometryClipmap.h to WebAssembly, exposing the native planner, shared lattice and five native index variants to WebGL2. The browser samples an analytical heightfield at world lattice vertices. It can move the observer through negative coordinates, vary ring count or toggle triangle edges.

Build with EMXX pointing to em++ and run:

    sh demos/geometry-clipmap/web/build.sh /path/to/web-demos/geometry-clipmap
    python3 tools/site/build.py build --out /path/to/preview --demo-root /path/to/web-demos

The local HTTP cold/repeat Chrome draws took 174/30 ms. Moving the observer changed 105,496 pixels. Two rings drew 3,456 triangles versus 6,400 for four. Returning to the original configuration reproduced all pixels. See docs/evidence/geometry-clipmap-web/browser.json and the bilingual article captures. Online publication follows main.
