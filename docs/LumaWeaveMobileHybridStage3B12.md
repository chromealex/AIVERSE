# Stage 3B.12

12a4d9d25fbf98d67e48187f87493cd2d632b492 adds bounded desired jobs, ticket-validated CPU completion, pending GPU upload queue, per-frame attempt limit and unload/revision forwarding. Caller feeds clipmap deltas and immutable geometry jobs; after revision advance re-request all desired keys. GPU LRU can evict a desired brick without notifying this bridge; residency reconciliation remains required. Pending uploads are key-ordered, not priority ordered. No worker pool, native activation, builds/tests or main merge. Next: reconcile residency and connect hybrid ray generation.
