# Streamed collision during client prediction

Implementation 9e5f90b7f5.

Compared `engine/net/authority/Session.cpp`, `apps/actor/client.cpp` and `tests/world/async.cpp::exampleIntegration` at `0518516ddd`. Last reported migration 31.3% moved and 57.5% written.

## Integration

For a streamed arena use a dedicated `ReplicaClient` match with its asset reader installed by `headless_actor.arena` or `headless_actor.mixed`. Call `actor_authority.replica`, then `actor_authority.update_streaming(c)` once per frame before the first `update`. Extra polls may follow in that frame. Close the replica's actor land when the session ends. The headless admission probe continues to consume confirmed snapshots only.

`actor_prediction.prepare` uses spawn zero before the first accepted view. After that it selects the local slot in the packed view and requests the regions around both predicted and confirmed positions. `actor_land.prepare_client` shares the existing wall loader, SHA checks, collision world, memory budget and retry mechanism. Its radius is the greater of 32 and sprint speed times 256 ticks plus 16, with the original conversion to seconds before multiplication. Each prediction, including replay, separately checks a one-tick sprint radius plus eight using the original division. If coverage is missing the client still queues and sends the input while leaving the pose untouched. The client never invokes the authority's global streaming gate.

## Comparison

A temporary probe on the build volume ran the native `exampleIntegration` body against `examples/world/streamed` with the original server and client. Seed 3, 60 Hz simulation, 17 ms per poll, forward 1000 and 1500 authority ticks per walk. The second walk changes the first spawn to [25, 2, 32].

| Route | Native server Z, Q16 | Native predicted Z, Q16 |
| --- | ---: | ---: |
| Through arch | 10270772 | 10276232 |
| Into wall | 4043505 | 4043505 |

The fixed test compares exact authority coordinates. Both number modes check the native spatial bounds on both sides, grounded status and the 40 MiB resident budget. The native predicted pose can be ahead by an input depending on asynchronous delivery. The Fledge test drives the ordinary single-threaded loader over successive updates. It tests delayed coverage and retained confirmed ground during a long correction separately.

Initial test bounds of 30 server updates and 12 updates for the second region expired before coverage. The example admits two simultaneous jobs and has the default 30-update retry delay. The test now waits for the required state within 160 updates and checks the confirmed ground on every update of the correction. No streaming budgets or retry settings changed.

`fledge test --filter "streamed prediction" actor_prediction_stream_test.fdg` passed 2/2 fixed and 2/2 with `--feature float`. The two fixed authority coordinates matched the native probe exactly. The ordinary `actor_prediction_test.fdg` regression passed 3/3 fixed. Manifest and whitespace checks passed. No threaded replica reader or real network endpoint was exercised.
