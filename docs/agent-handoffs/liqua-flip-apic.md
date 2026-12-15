# LIQUA FLIP/APIC · 5.0

## 2026-12-16 · F14 plan

Continue claude/project-thread-tf8bqe at 90f03708d692a3da29955dd45093a4b37f01e75d.
Bounded water in a closed box. Use the existing LiquaSolver particle store, persistence
and host hooks. Transfer to face velocities, project with atmospheric air and sealed
walls, and transfer velocity changes back to particles. Check divergence and GPU parity
for both scalars. No duplicate shallow-water owner. APIC and large scene scaling remain
later work. Tests NOT RUN. See docs/features/liqua-flip-apic.json for paths.

## 2026-12-16 · F14 · claude/project-thread-tf8bqe

Plan 66aac1a17de31527beeeb55c4430e8c1fa1b44b8. Implementation ec7b40ac78cd7ba23f6b3438be84a2651773bbcf.
The exact paths are in `docs/features/liqua-flip-apic.json`. In `engine/fluid/LiquaFlip.h`
the `flipSubstep` hook drives the existing persistent LiquaVolume. The MAC grid
is reconstructed every step. `GpuLiquaFlip.h` supplies stable gather, pressure and
particle update passes. `apps/editor/core/LiquaOps.cpp` uses `liquaRunWith` for the
existing volume preview and explicitly rejects unsupported FLIP inputs.

- CTest via `./run-tests.sh --no-build --build-dir "$D/mac" --filter "^(liqua_flip|liqua_lattice|liqua_ecs|liqua_nereid|liqua_data)$"`.
  Check `docs/evidence/liqua-flip-f14-mac.json` and `docs/evidence/liqua-flip-f14-mac.log.txt` for the recorded commands and results.
- Dam break with 288 water particles preserved count across 60 steps. First-step
  squared divergence sum fell from 3.84755 to 0.1366717 in Fixed and from
  3.849444 to 0.1365658 in FloatReal. Save/load continuation, invalid size
  checks and restoration on mid-batch refusal passed.
- Metal via the project compute harness selecting `runLiquaFlip` on both scalars.
  All positions and velocities matched exactly for 12 Fixed steps and within
  3.8e-7 absolute error for 4 float steps. GLSL for all three passes compiled to
  Vulkan SPIR-V and passed GLES 3.1 syntax in both modes. Device runs pending.
- Rebuilt the native operation and linked the MCP executable against matching
  prebuilt dependencies. Registry and `tests/liqua_mcp.py` passed. Skills,
  architecture, numeric modes and compute catalog passed. No live Studio UI,
  full Mac gate, CI or publishing here.

Follow-up: run the device suites and Studio. Add sorted particle bins before
raising limits, then affine APIC transfer and saved scene solver selection.
No APIC matrices, heat, SDF, open volumes or bodies supported by this FLIP path.
No automatic GPU runner. The existing PBF solver and map schema stay the default.

### F15 plan · 2026-12-16

Resynced main 5e16bb0805 in 5c1760faf06726f8dc265746e78298e06528a288.
No newer solver branch found. Persist the solver in maps and simulation saves,
keep legacy volumes on PBF and verify FLIP and lattice preview in a native
StudioSession workflow including undo, redo, save and reopen. Tests pending.
