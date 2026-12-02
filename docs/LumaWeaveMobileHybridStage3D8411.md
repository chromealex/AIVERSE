# Stage 3D.8.4.11

Commit 3b1c9b9357d78bec6a080f05e31d1a76b1b22f63 adds CPU median-split BVH over bounded CSG volumes, leaves up to eight entries, conservative brick queries with visit/output budgets, always-retained intersections and unbounded edits, and restoration of original operation order. Build replaces snapshot only on successful validation. Host supplies ghost-inclusive bounds and conservative margin. Refit, incremental GPU upload, signed atlas and native integration pending. No builds/tests or main merge.
