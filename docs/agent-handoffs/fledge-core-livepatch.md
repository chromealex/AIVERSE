# LIVEPATCH in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/live_session.fdg`: offers, the session with its phases and results, `Change` and `Owner` as function values, `steps`/`change` (publishes
  once, takes back only what it published, an error of the host means that the state is unknown), proposals of this device, `Authority`, `is_refresh`.
- `live_looks.fdg`, `live_files.fdg`, `live_effects.fdg`, `live_ground.fdg`: the owners. They read what comes in through `patch_payloads.fdg` and call the
  brushes, texture graphs, particle programs, effects of things and post effects of the engine in Fledge directly. The host gives the rest as functions.
- No side in C++ on purpose. The headers stay until their callers are Fledge; they are listed in `docs/fledge/core.md`, "Ready, waits for its callers".
- Checked, old headers beside the modules in one program, hosts that refuse and fail at random, traces of all host calls: 14 owners, 40,000 random changes
  each; 10,000 sets of textures (graphs and PNG/JPEG); 40,000 routes and shaders; sessions with 1,035,120 steps. 0 differ, but for:
  - pictures that were damaged on purpose: Fledge refuses 193 that the old decoder took, 6 cut JPEG files get other pixels in the missing part;
  - 20 post graphs with a misspelt output, which only the stand-in for the compiler of the test let through.
- Only by their own tests, not beside the old code: proposals, `Authority`, `is_refresh`, settings, the thread of texture work.
- The model that lies over a file is compared by its bytes, not by its pointer. `random` of `propose` is given by the host: std `crypto` needs libsodium.
- Left in C++: `ObjectPatch.h`, `LogicPatch.h`, `Relaunch.*`, `LuaTwinParity.h`, `NativeParity.h` hold the C++ `Simulation`; `SoundGenHost.h` ties to
  `audio::AudioEngine`; graphs of shaders are compiled by `engine/render/graph/ShaderGraph.cpp`, so `shader` and `compile` are given by the host.
- Not run: the `livepatch_*` tests of the tree (they run the old headers), speed, a real frame.
- Next: `engine/mods`, `engine/atlas`.
