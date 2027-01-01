# Client motion in shared arenas

Implementation 3c25a9cc63.

Compared with `engine/net/authority/Session.cpp` at `ba0ad7807e`. Last reported migration 31.3% moved and 57.5% written.

## Integration

Use `actor_authority.replica(conn, content, match)` with a separately prepared `headless_actor.Match` in role `ReplicaClient` and an ordinary collision map. It refuses a simulation role or streamed land. Keep `actor_authority.client` for probes that only need the latest confirmed state. The replica never steps the full simulation. Read the local slot from `c.latest` and its predicted pose from `c.predicted.h.people` after the first accepted view, unwrapping both optionals.

`actor_prediction.fdg` follows `Client::syncGridColliders`, `predict`, `poll` and `submit`. It retires missing structures before applying new or changed bounds at the original collider IDs. Identical buildings preserve their collision generation. Only the local seat and its private locomotion body are read again from validated records, using the slot key even in a sparse character view. Reconciliation removes acknowledged inputs and replays the rest against the new collision state. Submissions run the same prediction immediately. Server and replica use the same motor in `actor_play.fdg`, including locomotion, and the same separation function for visible solids. A seated character or a character still diving retains the authoritative pose. The replica does not include streamed collision coverage, failover or classic snapshot decoding. Leave the C++ consumers in place.

## Comparison

A temporary probe on the build volume compiled the original `tests/shared_match_test.cpp::overTheNetwork` through the second moving interval with the flags and link dependencies of `nemi_shared_match_test`. It sampled the predicted pose before each server step, retaining the native equality check. The scenario idles for 20 ticks, moves 60 around a porter up to a keep, destroys the keep, idles 10 and moves for 40 more. For the 100 moving ticks in order from 1, accumulate `i * (q16(x) + 3*q16(y) + 7*q16(z))`.

| Measurement | C++ fixed | Fledge fixed |
| --- | ---: | ---: |
| Predicted positions equal to server | 100 | 100 |
| Weighted sum | 33113156661 | 33113156661 |
| Z before demolition in Q16 | 635633 | 635633 |
| Final Z in Q16 | 1291033 | 1291033 |

The other fixtures test two queued inputs on seat two, replay after the first acknowledgement, a changed structure with the same ID, and independence from the server collision map. The tests use loopback without external connections.

`fledge test --filter "actor prediction" actor_prediction_test.fdg` passed 3/3 in fixed and 3/3 with `--feature float`. Float compares the predicted pose with the float server at every moving tick. The numerical C++ reference is fixed only. `fledge test --filter "strategy session" strategy_session_test.fdg` passed 3/3 in fixed. The manifest and whitespace checks passed. Streamed worlds and failover were not tested.
