# LivePatch — continuation handoff for Stages 36–37 (written at a context limit)

Branch feature/livepatch-dec05; handoffs for Stages 33, 34 and 35 are next to this file. Mac job 47-livepatch-stage33-35.sh covers 33–35. Do not report "ready to squash" until it has passed.

## Building blocks already present
- A Stage 33 live data reload of any registered owner is recorded in the command log. Save states and replays reproduce it.
- `SimSnapshot` and `Simulation::serialize` give an authoritative snapshot that includes the reload state.
- Stage 34 generates the C++ module and carries it over to a branch and a build.
- Stage 35 swaps C++ in place on desktop Debug. Packets carry only a hash.
- MARKUP repro bundle and Stage 2 paused refresh already exist (see the earlier sections of docs/livepatch.md).

## Stage 36 — Android/iOS hot relaunch with two options for the owner
The device never loads code. When a logic edit targets a mobile session, the agent offers:
1. "Check in Lua now":
   - This is a preview-only data or Lua equivalent applied live through existing owners.
   - Use rules tuning or native config (Stage 33) when that can express the edit.
   - Gameplay Lua runs only as preview, is never persisted and is flagged by lua_policy.py.
   - The receipt records "preview".
2. "Rebuild and check from the same tick":
   - The device writes a relaunch bundle: `Simulation::serialize()` (it holds the command log with every reload), the tick, the build SHA and the project hash.
   - The bundle goes through the bridge, as a bridge upload like MARKUP feedback, bounded and authenticated.
   - Stage 34 carry-over then builds the commit, and aiversebuild redeploys it.
   - The new build calls `deserialize()`. A `code:<id>` swap whose version is not present is refused, so a snapshot that holds a desktop swap must be refolded with "static". The new build already contains the code, so drop or translate those reloads.
   - The new build pauses in MARKUP at the same tick.
   - Parity check: run N ticks of the Lua or data preview from the same snapshot and compare the state hash and the touched NativeState and fields with the C++ build. Report differences in the receipt.
- Suggested pieces:
  - kind or option fields in `livepatch_propose` (options: ["preview","relaunch"]) and the device receipt of the chosen option;
  - a `relaunch` bundle endpoint in store.py and server.py;
  - client restore-at-start through the existing save-state load path;
  - a test that serializes on one Simulation, loads in another with a different (static) module version, and checks the parity report.
- Galaxy A05s on the Mac (adb): MAIN runs device jobs. Look for an existing android acceptance framework (`grep -ri a05s docs tools`) and the 30fps branch feature/a05s-30fps-dec05.

## Stage 37 — Web wasm module reload
- Investigate Emscripten side modules (`-sMAIN_MODULE=2` / `-sSIDE_MODULE=1`, dlopen) against a separate-instance reload.
- The fast-startup HTML5 contract (docs/agents/contracts/build-testing.md) may rule out MAIN_MODULE size costs. Measure first.
- If side modules are too costly, Web uses the Stage 36 relaunch path (page reload with the snapshot in IndexedDB).
- The `code:<id>` target and NativeAbi.h apply unchanged if dlopen works. The toolchain identity then needs an emscripten branch.
