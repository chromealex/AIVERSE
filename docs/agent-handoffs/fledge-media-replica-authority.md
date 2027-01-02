# Standalone replica schema and server

Implementation `45cda20746` on `3e9d8475e2`. The base progress report was 31.4% switched and 58.5% written.

## Native comparison

- `engine/net/replica/ReplicaSchema.cpp` → `engine/fledge/replica_schema.fdg`. Copied declarations, lookup, protocol hash with byte-length-prefixed names and IEEE double bits, class layouts, reliable values and patches. The independently calculated prop schema hash is 1494787603546974826. The existing replica_layout owns validation, normalization, quantization and splice encoding.
- `engine/net/replica/ReplicaServer.cpp` → `engine/fledge/replica_authority.fdg`. Preserves raw values alongside quantized state, 1024-value batches with flush before ownership or position changes, visibility, leases, budgets, admission, callbacks, poll order, 512-message cap, per-tick input limit, snapshot delivery and counters. `engine/fledge/replica_host.fdg` exposes its constructor separately so both the native closure and standalone server use the same host and scheduler.
- A caller supplies an admitted net_conn connection and the current time to attach, xyz triples to set_viewers, and calls close on shutdown. Only the full-server rejection uses the supplied attach clock. No external network or new transport implementation.

## Verification

`tests/fledge/modules/replica_authority_test.fdg` was staged with engine/fledge modules on the configured build volume. Pinned JIT `fledge test replica_authority_test.fdg` and `fledge test --feature float replica_authority_test.fdg` each passed 9/9 (four new and five imported). Initial staging ran out of space and resumed on the same volume. Initial checks caught callback syntax and a protocol integer conversion. The reliable-vector fixture first failed because the position field must be unreliable. The fixture now disables relevance indexing for this class.

The two loopback connections repeat the random draws and operations of `tests/fledge/replica.cpp`, including 25% loss in each direction for one peer, 300 objects, ID reuse, ownership changes and 900 ticks. All snapshot bytes and the five final counters produced the original digest `078357aa0ae87917`. Known objects converged on positions, samples, integers, flags, names and owners. Further checks cover reliable vector, quaternion, integer, text and delta encoding, clipping, malformed input, callbacks, throttling and kicks.

The reference is the checked-in native test and its original expected digest. No fresh native build or generated library run was made. Next, integrate the registered paths and rerun the native replica suite with regenerated libraries before retiring any C++ caller. Client wrappers, application selection and source retirement are outside this change.
