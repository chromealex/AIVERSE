# Animated UI model

Open the demo in a WebGL 2 browser. Pause, advance one 60 Hz animation step, reset to the initial pose, or resume playback. The model is the existing portrait from the client controls example. The view uses the RmlUi dynamic image source and an independent animator.

With the Emscripten SDK active, use an existing Release web client build produced by `aiversebuild --target web` with the Makefiles generator. Run `bash demos/ui-model-view/build.sh <web-build>/.temp/build/web <output>`. The script reads the client response files to reuse its includes and static libraries. Serve the output over HTTP.
