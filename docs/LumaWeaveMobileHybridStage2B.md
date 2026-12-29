# Stage 2B — screen traversal reference

Implementation: b6a5ab8a95137ad9243b08716cc3ace0b3281b04, engine/render/LumaWeaveScreenTrace.h, since 6.0.0 engine/fledge/screen_trace.fdg.

API traceScreen accepts projected pixel endpoints, normalized device depth, thickness, visit budget and start bias. It clips hierarchical cells, rejects nonoverlapping depth ranges, visits children in entry order and returns earliest confirmed hit, miss, invalid or budget exceeded. Confidence fades near screen edges.

Limitations: CPU reference only; dynamic stack allocation, nonlinear depth thickness, clear depth assumed 1, no material or normal rejection, no GPU dispatch. Caller must clip/project world rays correctly and convert thickness to device depth. Budget exhaustion is not a confirmed miss. Tests/build not run. Next: GPU reduction and bounded traversal, per-view RHI resources, projection-aware thickness and acceptance. No main merge.
