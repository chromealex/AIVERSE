# Rule hosts · 5.2.0

Branch feature/aiv520_rules_host starts at
5aa63c4ea151d1dcf14af63e6e1d81c7af050ac7.
Scope is the four gameplay checkpoints in [the plan](../gameplay/mechanics-5.2.md).
Reuse the existing heat, inventory, equipment, IMPRINT, gate and navigation
owners. Bind only trusted host actions, keep state in ECS and run the
native Simulation consumer in both numeric modes. Deployment, authoring
and live network checks remain open.
