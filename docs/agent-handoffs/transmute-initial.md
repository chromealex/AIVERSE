# TRANSMUTE · Delivery record

Gameplay, 5.1.0, `feature/aiv510_transmute`, starting at `5755f7a59dcf8781b426bf87264647b64a19fd99`.

The [plan](../gameplay/transmute.md) and [roadmap checks](transmute.md) cover the first commit. This stage targets the native ECS policy only. The existing attribute-modifiers API supplies derived stats and physical-interactions owns carry/push policies. Neither is an authoring channel for changing arbitrary base properties. Bind exactly one existing numeric field and unit per rule, with opt-in ranges on both entities. Keep the existing field as sole authority.

Scope in [manifest](../features/transmute.json). Require bilateral validation, generation-safe handles, zero tracked writes on rejection, exact swap on acceptance and intact snapshots in both numeric modes. No persisted IDs or commands allocated here. Keep this branch partial until the remaining five stages are verified. Test results go into the [stage log](transmute.md).

## Stage 2 · Quantity transfer

Base `04c7563130313052544252e2eeaffb0300be68e4` on the same feature branch. Extend the existing gameplay/transmute item and manifest in place. Require explicit permission on both sides, a positive quantity and a strictly increasing sequence per source and property. Reject overflow or precision loss before mutation. Verify that rollback restores both balances and the sequence. Keep copy operations and timed leases separate from conservative transfer.
