# The quality governor steps down on a device whose every frame is longer than 250 ms

PR pending.

## Problem

`QualityGovernor::update` treats a frame over 250 ms as loading or a pause while it is isolated, and as slow from the third in a row, so that a weak phone that never renders a frame under 250 ms still steps down. In the client that case never happened: `platform::detail::FrameClock` clamps dt to `kMaxDt = 0.25`, so every longer frame reaches the governor as exactly 250 ms and `ms > 250.0f` is false. Such a frame then counted as the best frame seen (250 ms), which made the slow bound 337 ms, and no step followed. The existing test case passed because it feeds 600 ms directly.

## Change

- `engine/render/QualityGovernor.cpp`: `ms >= 250.0f`.
- `engine/render/QualityGovernor.h`: the comment names the bound and the clamp.
- `tests/tests.cpp`, `lighting_quality_governor`: a case fed with 250 ms frames, as the client delivers them.

## Verification

Code commit 4737fc5bc.

- `QualityGovernor.cpp` and the cases of the test compiled alone with Emscripten 6.0.13 and run under Node on Windows. Fed with 250 ms frames for 40 s from medium tiers: main keeps shadows 2 / lights 2 (0 steps), this branch reaches shadows 1 / lights 1 (2 steps). Unchanged on both: 600 ms frames reach low; a 33.3 ms cap changes nothing; one 250 ms frame between smooth frames changes nothing.
- Fork CI run 47378698550, Linux x64 gcc with `-Werror`: `aiverse_tests` built and passed (the new case is in `lighting_quality_governor`).
- Not run: a device. None of my devices has frames of 250 ms or longer in a match.

## Next

A device that is uniformly slow but under 250 ms (an iPhone 8 in Safari at 73 ms a frame) still never steps: slow is defined against the best frame seen. That is a separate question.
