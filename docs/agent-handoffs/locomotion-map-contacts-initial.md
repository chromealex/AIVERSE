# Locomotion map contacts · 2026-12-04

Base fa999ee7cbeaddeb49db7185728026d1794b68ce on codex/locomotion-map-contacts-dec04. Existing character-locomotion, spatial collision and NEREID owners. Read immutable map contacts from tagged boxes and NEREID bodies. Server and client prediction must share a deterministic fixed-point sampler. Leave movement state in LocomotionBody and preserve maps without opt-in. Scope in docs/features/locomotion-map-contacts.json. No tests run. Next verify entry, exit, invalid tags, save/rollback and prediction before delivery.
