# GL non-blocking first-use builds: one-shot passes never lose a draw

Pull request #307, review follow-up (branch `fix/pr307-dec05`, from the PR head with `main` merged).

## Problem (review)

With deferred builds and `KHR_parallel_shader_compile` a bind skips the draws of a pipeline whose program is
still building. That is right for per-frame passes (the next frame draws it), but a pass that draws **once**
into a texture it keeps (capture, bake, cached field) would stay without those draws until it is redone.
Only skirmish was checked, and native Android GLES takes the same path when the driver has the extension.

## Change

- `engine/gfx/PendingProgramBind.h` (new, no GL types): `gfx::bindMaySkipPendingProgram(state)` is the one
  rule. A bind may skip only with deferred builds + parallel compile, without `AIVERSE_BLOCKING_SHADERS`, and
  never for a `ShaderDesc::requireLinkedProgram` shader or inside a pass that requires linked programs.
- `engine/gfx/Gfx.h`: opt-in `PassDesc::requireLinkedPrograms` and `RenderTargetPassDesc::requireLinkedPrograms`
  (default false) for one-shot passes; comments on `ShaderDesc::requireLinkedProgram` and
  `Device::setDeferredShaderBuild` state the rule. Other backends do not skip and ignore the flag.
- `engine/gfx/gl/GfxGL.cpp`: `GLShader::requireLinked` from the desc; the HDR variant made in `hdrPipeline`
  keeps it (before, the variant of a `requireLinkedProgram` shader was created deferred and could be skipped);
  `beginPass` / `beginRenderTargets` set the pass flag, `endPass` clears it; `programFor` asks the rule.
  `warmPipelineColorStatus` still reports Pending (warmup never waits).
- One-shot passes marked: reflection probe bake (`Renderer3DProbes.cpp`: probe sun shadow, the six faces, the
  GGX prefilter) and the sky shaft field of `PhysicalSky.cpp` (kept until its key changes). The terrain
  tier/bake shaders already use `requireLinkedProgram`.
- `tests/tests.cpp` `gl_pending_program_bind`: every input of the rule and the flag defaults, no GPU.

## Verification

- C++ is not compiled in the cloud container (owner rule 2026-12-05); a focused Mac job builds `aiverse_tests`
  and runs `gl_pending_program_bind`, `ui_spare_buffers`, `lighting_quality_governor`. Result: see the next
  handoff entry / PR comment.
- `tools/agents/check_feature.py`, `tools/layers/check_layers.py`: run, see the PR comment.
- Not run: a browser/Android run with a probe bake in deferred mode (needs a device; the bake is rare in the
  client); Metal's `setAsyncPipelineVariants` (renderbench walk only) has the same kind of skip and does not
  read the pass flag yet.

## Next

- Device check of a level with reflection probes in Chrome desktop (deferred + parallel compile): probes
  match `AIVERSE_BLOCKING_SHADERS=1`.
- Optionally let Metal's async HDR variants honour `requireLinkedPrograms` too.
