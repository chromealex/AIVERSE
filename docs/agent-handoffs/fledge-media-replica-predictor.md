# Replica input prediction

Implementation `cdb9e429ee` on `1acf50761a`. Last reported progress was 31.4% switched and 58.5% written.

## Native comparison

`engine/fledge/replica_predictor.fdg` implements the generic Predictor in `engine/net/replica/Replica.h`. Each local input enters the queue before the shared gameplay step runs. Reconciliation removes only the acknowledged prefix using the signed 32-bit sequence difference, rewinds to the latest authoritative state, replays the remaining inputs in order and returns the caller's difference. Reset clears all pending frames. Arrays compact once the retired prefix reaches the live count. No inputs are discarded to enforce a size limit.

Use begin with a concrete initial value and value types or immutable snapshots. For mutable records use owned with state and input copy functions. The step returns the new state and treats its input as read-only. Prediction stays outside the authoritative simulation. Schema, server and client APIs live in replica_schema, replica_authority and replica_guest.

## Verification

Pinned JIT on the build volume passed `fledge test replica_predictor_test.fdg` and `fledge test --feature float replica_predictor_test.fdg` with 9/9 each, four new tests and five imported. The staged source was `tests/fledge/modules/replica_predictor_test.fdg`.

- Repeated `tests/replica/replica_tests.cpp` predictor_reconciles_with_toy_step against the standalone server and client. Used the player fields and clock from ReplicaTest.h, 50 ms one-way latency plus up to 10 ms jitter, 20 warm-up ticks, 400 inputs, and a server teleport at frame 300. The original bounds passed. Correction before teleport stayed below 0.011, the teleport correction was between 4.9 and 5.1, the final error below 0.05 and pending count below 16.
- Checked wrap at 2^32, exact half range, repeated acknowledgements, prefix ordering, reset, mutable input and authoritative snapshot isolation, and 8192 inputs with a 12-frame pending tail.

Comparison used the original C++ test source. No native build or generated library run was made. `apps/place/PlaceClient.cpp` still consumes the C++ template with CharacterState, world rewind and body replay. Keep the header until native consumers migrate. A future Place client port must supply its real physics step and rewind before reconciliation.
