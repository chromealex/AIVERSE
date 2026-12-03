# MACRO renderer on wasm32

Commit `60882afbb54834198d32ff3932357f127994ad1c` changes the type of the 32-pipeline limit in `engine/render/MacroSurfaceRayRasterBudget.h`. The sole reader compares the limit with the signed result of `std::count_if`. The comparison now compiles with sign warnings treated as errors on wasm32. The limit still counts failed variants.

GitHub Actions job [Web build](https://github.com/chromealex/AIVERSE/actions/runs/46936858143/job/143660992399) rejected the previous comparison in `engine/render/Renderer3DModels.cpp`. The following focused compilation passed with Emscripten 7.0.1 and Python 3.12. `file` identified its output as a WebAssembly binary object. Python 3.8 failed to launch this SDK.

```sh
em++ -std=c++20 -Werror=sign-compare -I. -Ilibraries/include -Ithird_party -c engine/render/Renderer3DModels.cpp -o "$TMPDIR/Renderer3DModels.wasm.o"
```

The full Web CI build and the merged-tree Mac quick run are separate integration checks.
