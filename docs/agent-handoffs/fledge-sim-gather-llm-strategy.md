# Gather Lab advice during delivery

Implementation 29ee22acfe.

Base `99b828cfd3`. The source reference is
`examples/native/universal_ai_gather/native/CommunityLlmStrategy.h`.
`engine/fledge/game/gather_llm_strategy.fdg` uses the match's
`ai_llm_bridge.fdg`, shared tick budget, worker, society and creative trip.
There is no provider or network access in this stage.

A worker can request a preference only during an accepted creative trip
when both node topics can be disclosed. The five facts contain curiosity
and the worker's own successes and failures for each node. A pending
request is cancelled if the disclosure or observed revision changes.
The worker uses at most one attempt per trip even if the credit grant
fails. Advice expires after 3600 ticks and cannot override a scored trial.
Dialogue precedence, cancellation on departure and the delivery hook are
owned by the lab. The version-1 cache preserves the accepted-trip number
when the preference is cleared.

The native source comparison covered request fields, catalog, first-hand
origin, TTL arithmetic, the 28-byte record, and the load validator.
`tests/fledge/modules/gather_llm_strategy_test.fdg` checks the archive,
filtered facts, a recorded command using the actual project and shared
bridge, loss of disclosure, refusal without a turn and expiry. The pinned
compiler accepted the source and the test with `fledge check`. Runtime
checks remain pending during the build hold. Next run the module tests and
compare the strategy and combined cases in `tests/tools/fledge_headless_gather.py`
against a deterministic C++ host with the native Gather module attached.

Progress at this stage was 31.3% switched and 55.5% written.
