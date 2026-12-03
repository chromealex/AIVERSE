# PRISMA frame compositor

Build with an activated Emscripten SDK and serve the resulting directory over HTTP.
On a local Mac, pass a build directory using the BUILD_DIR variable.

```sh
bash demos/prisma-compositor/build.sh "$BUILD_DIR"
python3 -m http.server --directory "$BUILD_DIR"
```

The 640 × 320 WebGL2 view submits an authored four-pass graph through Prisma::configure, scenePass and resolve. Enable glow, adjust its intensity or reset to compare the source and composited frame. The pass counter is read from the engine after rendering.
