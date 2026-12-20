# TRANSMUTE · Delivery record

Gameplay, 5.1.0, `feature/aiv510_transmute`, starting at `5755f7a59dcf8781b426bf87264647b64a19fd99`.

The [plan](../gameplay/transmute.md) and [roadmap checks](transmute.md) cover the first commit. This stage targets the native ECS policy only. The existing attribute-modifiers API supplies derived stats and physical-interactions owns carry/push policies. Neither is an authoring channel for changing arbitrary base properties. Bind exactly one existing numeric field and unit per rule, with opt-in ranges on both entities. Keep the existing field as sole authority.

Scope in [manifest](../features/transmute.json). Require bilateral validation, generation-safe handles, zero tracked writes on rejection, exact swap on acceptance and intact snapshots in both numeric modes. No persisted IDs or commands allocated here. Keep this branch partial until the remaining five stages are verified. Test results go into the [stage log](transmute.md).
