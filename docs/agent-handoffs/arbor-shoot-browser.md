# Larch cone on its shoot

Stage 8826e100e extracts a local 85 mm neighbourhood of the real native larch review cone, preserving positions, normals, texture coordinates, triangle indices and source material groups. The viewer includes 368 cone triangles, 280 woody branch, shoot and spur triangles, and 2,184 needle triangles. It uses downsampled colour textures and simple directional shading.

With NumPy and Pillow run:

    python3 demos/arbor-shoot/web/build.py /path/to/generated/larch/cone-review-gallery /path/to/web-demos/arbor-shoot

The input directory contains scene.gltf, scene.bin, scene-cone-review.json and their textures. In Chrome WebGL2 the first usable local frames took 1,797 and 446 ms. Rotating changed 164,375 pixels, zooming changed 322,854 and hiding only the cone changed 294,250. See docs/evidence/arbor-shoot-web/browser.json and shoot.jpg. The bilingual field article links the SHA-pinned bundle. Public deployment follows main.
