# Notes from the port

What the workers of the port found out, so that nobody finds it out twice. How to work is in [Fledge in the engine](../fledge-in-engine.md); the state of the whole is in the
[common handoff](../agent-handoffs/fledge-port-for-codex-2026-12-29.md).

## The language

- `int` has 32 bits, `long` 64. `u8`, `u32`, `f32` in arrays and fields only hold data; calculate in `long` and `f64`, or in `f32` where the C++ did. `int(x)` of a number that does not fit stops the program:
  `unchecked(int(...))`. Arithmetic that wraps around stands in `unchecked(...)`. A negative int in `[u32]` or `u8` fails. A `long` into a `u16` or `u8` field of a value struct needs `int(...)`.
- `&` binds weaker than `-`. A literal or `a ? b : c` of literals is `f64`: write the type (`let x: f32 = ...`). Inside `vec3(...)` an element of a module table of `f32` needs `f32(...)`.
- Module constants hold only literals; a table is a `fn` or a `let` of numbers or texts. No arrays of texts at module level in libraries (FDG0019): `generate.py` then writes nothing, look at its last line.
- A slice `xs[a..b]` is a copy. `xs[i]` of a struct is the struct itself, of a value struct a copy.
- `[]` in an argument stays in the memory of an object with state. Vectors and `mat4` do not work in functions with a type parameter. `==` does not compare arrays. `m[c] = ...` of a `mat4` in a loop of a
  function that pushes stops the compiler: build the matrix with `mat4(...)`.
- With `let f = g()?` the vector fields of `f` have no type: `let f: T = g()?`. `if` gives no value. `== none` does not narrow: `if let`. `m[key]` of a missing key stops the program: `has(m, key)` first.
- `<` does not compare vectors: if this message stands at a call such as `ecs.row`, another file has a plain function with the name of a generic one. Rename.
- A parameter or a local must not have the name of an imported file, also not in `exports/*.fdg` (FDG0004, seen only when all is generated). `use stock as promises` helps.
- `random.below` of std is not `Random::below` of the engine. The hash of `Dictionary`-like tables is by insertion.
- Not a number: `!(x<a)&&!(b<x)` is true of it, `x>=a&&x<=b` is not. Use `real.in_range`, `real.at_most` where the C++ asked the second way.
- Always run package tests with `--interpret` too: the interpreter had faults of its own.

## Between Fledge and C

- Exported names, structs and enums are unique in all libraries together. Fields of a struct cross with the largest first: fill by name, order the C++ struct in the same way. Structs with texts do not cross.
- What an export returns lives until the call after next on the same thread. Copy it, above all before another call. `nemi_fdg_error()` is null without an error. An error in Fledge that C++ calls is silent
  unless somebody asks for it.
- Arrays cannot cross in callbacks or in results that are structs: one flat array, or a callback for each number. A `str` parameter is copied, `[u8]` is not. `T!` allocates at each call.
- A call costs 15-22 ns, a memory for the thread 50 ns more. Batch what is small. On MinGW a call costs about 210 ns.
- All generated `.c` files must come from one run of `generate.py`. Mixed ones link and give wrong results.
- Public C++ headers do not include `nemi_fdg.h` or `Call.h`: their `Vec3` and `Entity` clash with those of the engine.
- Memory from Fledge is aligned to 8 bytes: copy rows into `alignas(16)` types with `memcpy`.
- Objects with state: a state that calls C through a function value never frees what an operation made. Go through a door (`gpu.ask`, `AskDoor.h`). Look at memory over 60,000 frames.
- wasm32: `long` and `size_t` of C have 32 bits.

## Comparing

- GCC evaluates arguments from right to left, Clang from left to right. Never two random numbers in one call or in the operands of one `+`; `tests/fledge/by_order.h`.
- GCC folds `sin` and `pow` of constants more exactly than `sinf` at run time: calculate tables in `f64`.
- Compare in both number modes: `-DNEMI_NUMERIC_FLOAT=1` found faults that the fixed numbers did not show.
- A header that moved lies in both trees, with its neighbours: otherwise the old program takes the new one.
- Small programs that are linked by hand: the libraries of a test build hold Fledge at `-O0` and make it look three times slower than it is. Speeds only with nothing else running.
- Results of `std::shuffle`, `std::swap` with a random index and maps with pointers as keys depend on the compiler. Look for them when sums differ.
- 31 whole matches with equal checksums did not find faults that `nemi_tests` found: run that too, one test in a process.

## By area

### Rendering

- `gpu.fdg`, `gpu_draw.fdg`, `gpu_list.fdg` are the device; the layout of command lists stands twice, in `Commands.h` and `gpu_list.fdg`.
- Models, draws and the queue of a renderer: `drawn_model.fdg`, `model_queue.fdg`; random scenes for tests: `model_trial.fdg` (grows only at its end); plain meshes: `mesh_draw.fdg`; water: `water_draws.fdg`.
- The pretended device needs `ANSWERS = 1` when times are polled. Its sums count labels and texts of what is made.
- Vulkan without a card: the driver there cannot trace rays. WebGPU: Tint builds from the sources of Dawn; `tools/webgpu/smoke.mjs` with `NEMI_WEBGPU_SWIFTSHADER=1`.
- `shaders.py` writes for 90 seconds; cut off, it leaves an old `generated/all.h`.
- The web demos `physical-sky-mobile`, `liqua-optics`, `prisma-compositor` have lists of sources of their own in `build.sh`.

### Game and world

- A new field of the rules: the same place in `rules_data.fdg`, `rules_packets.fdg` (take and put) and `engine/game/fledge/RulesFields.h`.
- `MatchCrossing.cpp` lends a match to Fledge. Do not develop it: it goes with setup, saves and the world.
- Match navigation uses `game/map_grid.fdg` for `request_path`, `serve_path_requests`, `set_path_mode`, `prepare_hpa` and `prepare_nav_mesh`.
  Repeated callers can lend their last answers to `serve_path_requests_into`. It overwrites them. `game/path_request_queue.fdg` owns the grid jobs, priorities, cancellation and result cache.
- Old fault kept on purpose: ores and trees that start at negative x or z never appear. Mending it changes existing worlds.
- Fault that `main` has too: `WorldScene` refused every piece of a world with a model without `.batching.json` or `.wind.json`, so `examples/world/streamed` showed nothing. It is mended in the port only.
- `NemiGame` opens a match of characters only with `"module": "actor"` in `game.json`.

### Studio and the editor

- `apps/editor/fledge/ops.fdg` lists the steps for an operation at its top. An operation asks its host (`ops.hand_over("ask", ...)`) and is called again with the answers. `tests/fledge/editor_ops.cpp` has the
  list of groups and the count of names. Compare by the same random calls to an old and a new `nemimcp`.
- `sed -i` on the links of `apps/editor/fledge` turns them into files.
- Code that calls C back while operations run belongs into the library of `tools/nemibuild/fledge`: nested calls into one library free its memory.
- View scripts are compiled into the game (`tools/fledge/scripts.py`), found by the hash of their text.

### Sound, net, platforms

- `engine/system/fledge` finds functions of the system at run time, without headers. Classes of Apple: `engine/platform/apple/fledge`, made by `bind.py` from `messages.txt`.
- The page of a browser: `engine/platform/web/fledge`, tests with played browser parts in `tests/web`.
- macOS code can be checked on Linux with `zig cc -target aarch64-macos` (no Foundation, so no `.mm`), Windows with MinGW and Wine (`env -i`), Android with its NDK.
- Packages that do not fit: `http/websocket` (a thread for each connection, OpenSSL), `crypto` (libsodium).

### Building

- `tools/skills/policy_packages.py` writes old paths: do not run it.
- Cloth and physics tests need `-DNEMI_ENABLE_CLOTH=ON` and `-DNEMI_ENABLE_PHYSICS=ON`. An empty list of targets for ninja builds everything. Three compiles of `StudioSession` at once need more than 16 GB.
- `git config core.bigFileThreshold 5m` before a push, otherwise git packs the generated C for minutes.
- `use image` of std is refused for wasm: PNG and JPEG stay with stb until there is a package.
- A new library: its first generated files are committed, and its target has the root of the repository as an include directory.
- `python3 tools/ecs/check_ecs.py .` and `tools/layers/check_layers.py` before a landing.
