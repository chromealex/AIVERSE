# Workshop command cards · 5.2.0

Base `3ee970e796`, branch `feature/aiv520_input_client`. Implemented, focused verification in progress.

Use the client’s InputFlow instance for visible script hotkeys, HUD shortcuts and pointer confirmation. Preserve the active page, script priority, capture and gameplay context. Plan a command from the live selection and validated target, then let GameCore perform authoritative validation. Exercise all 19 cards with normalized events on the Workshop map, including a rebound key and mouse button, touch release, cancellation, stale selection and enemy targets. Physical devices and a rendered HUD require separate checks.
