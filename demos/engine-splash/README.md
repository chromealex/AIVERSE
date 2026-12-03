# AIVERSE ENGINE startup

Drag the time slider to inspect a frame. Replay starts at the diamond. The last part
shows the idle pulse used while loading continues. This viewer calls the shared C++
splash evaluator through WebAssembly and draws its quads on Canvas 2D. It has no
game download, so there is no simulated loading bar.

With Emscripten active, run from the repository root:

```sh
bash demos/engine-splash/build.sh "$DEMO_OUTPUT/engine-splash"
```

Serve the directory over HTTP. To refresh the artwork after editing the source SVGs,
run `python3 tools/branding/logo/engine_intro.py` with Node and sharp installed, then
`python3 tools/branding/logo/loader.py` for the HTML shell.
