# quality-governor-absolute-materials — initial handoff (issue #312)

Owner: render (lighting / quality tiers)
Branch: feature/issue312-dec05 (from main 7b83ea987; #310 already in main)
Code commit: 82d0e5c4097c5f65b64b17da569014feed482c2d

## Decisions on the issue's three questions (delegated by the owner)

1. **Absolute bound: yes, 50 ms.** `QualityGovernor::kAbsoluteSlowMs = 50`. A frame over 50 ms is slow whatever the
   best frame was; "sustained" is the existing rule (more than half the frames of two consecutive 2 s windows, after
   the 4 s cooldown and the 30-frame warm-up). 33.3 ms (30 fps cap) and a steady 45 ms never step.
2. **Material tier joins the ladder, game-neutral order:** lights 3->2, shadows 3->2, materials 2->1, shadows 2->1,
   materials 1->0, lights 2->1 (top tier of each before any goes low; lights low stays last as before). Materials come
   before low shadows/lights because they also pick the terrain shader tier, the cost on fill-rate bound phones in
   every genre that has a terrain; they come after the top shadow/light tiers because on desktop-class tiers those are
   the larger, less visible cost. The order is fixed (deterministic, no per-game ladder): a game that needs another
   policy locks the governor and sets tiers itself. Hosts opt in by passing the tier to `reset()`; `-1` keeps the old
   4-step ladder (source compatible).
3. **No rollback of a no-gain step.** Frame time is the only signal on web and it cannot attribute cost to a pass
   (`PrismaAdaptiveResolution.h` rule); rolling back on a noisy CPU-side measurement would oscillate. A step that
   brought nothing is followed by the next step while frames stay slow; steps are given back only after the existing
   fast stretch (30 s, doubling). The gain of each step is measured for diagnostics only (`lastStepGainPct()`,
   `windowMeanMs()`, client log line `[quality] down|up: ...`).

## Changed paths

- `engine/render/QualityGovernor.{h,cpp}`: absolute bound, optional material tier, exact-reverse step up, diagnostics
  (`materials()`, `stepsUp()`, `netStepsDown()`, `lastChangeDown()`, `windowMeanMs()`, `lastStepGainPct()`,
  `hasStepGain()`); `reset()` now also clears the long-frame run.
- `apps/client/GameClient.{h,cpp}`, `apps/client/ClientUi.cpp`: pass the material tier, apply it with
  `Renderer3D::setMaterialQuality`, sync the pause menu, lock on a manual material choice, PRISMA follows the net
  applied steps (before, it stayed down after steps were given back), `[quality]` log line.
- `tests/tests.cpp`: new `lighting_quality_governor_absolute_materials` (CPU only, synthetic frame-time sequences):
  68 ms from the first frame reaches materials low on the 2nd step and the (1,1,0) floor; 33.3 ms and 45 ms never
  step; 52 ms steps; full 6-step ladder from (3,3,2); legacy 4-step ladder without materials; (1,1,0) start never
  changes; lock; a fill-rate device (68 ms -> 30 ms on low materials) measures ~56 % gain, gives materials back first
  after the fast stretch and steps down again; identical noisy sequences give identical changes.
- Docs: `docs/agents/lighting.md`, `docs/overview.md` + 8 translations, `docs/postfx.md`,
  `skills/visuals/aiverse-lighting/SKILL.md`; manifest, roadmap (`docs/devlog/systems.json`), feature policy.

## Verification

- C++ was not compiled in the cloud container (owner instruction: builds run on the owner's Mac). Build + test job
  queued for the Mac: `aiverse_tests` target, `aiverse_tests lighting_quality_governor` (both governor tests) and the
  `aiverse_client` target. Result: NOT RUN at the time of this handoff; see the next handoff / PR comment.
- Expected test values were cross-checked with a line-by-line Python model of `update()` (not evidence of the C++).
- Structural checks run on this commit: `tools/layers/check_layers.py` OK, `tools/genre/check_registry.py` OK,
  `tools/skills/catalog.py check` OK, `tools/agents/check_feature.py` 0 errors, `tools/agents/check_contracts.py` 0 errors.

## Device steps (B, owner devices)

Build the web client from this branch with the usual HTML5 preset and serve the skirmish sample (any match with
terrain); open the browser console to see `[quality]` lines.

1. Galaxy S7 (Chrome, Mali-T880, starts on low materials) and Samsung A05s (Chrome): play 3 interleaved 2-minute
   matches each with default settings and with `AIVERSE_ADAPTIVE=off`; record the median fps and every `[quality]`
   line. Expect no material change on S7 (already low), shadows/lights to low only if frames stay over 50 ms, and fps
   not lower than with `AIVERSE_ADAPTIVE=off`.
2. A05s: note its GPU name and start tiers; if it starts on medium materials and runs over 50 ms, expect
   `[quality] down: ... materials 0` within about 15-20 s and fps close to an `AIVERSE_MATERIALS=low` run.
3. iPhone 8 Safari (if available): default vs `AIVERSE_MATERIALS=low`; expect the default run to reach materials low
   (~14 s) and its fps after that to be within ~10 % of the `low` run (issue: 14.8 -> 31.4 fps).
4. A desktop at 60 fps: no `[quality]` line in a normal match (no regression).

## Risks

- A CPU-bound device over 50 ms walks the ladder to low without gain (accepted, decision 3; the gain is logged).
- Each material step retires model programs (shader rebuild hitch); the 4 s cooldown and the long-frame rule keep the
  hitch from triggering another step.

## Next

Mac build/test result; device steps above; then mark tests PASS with an evidence report and request integration.
