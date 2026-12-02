# Stage 3B.13

14ba72dc8883f5cdb17526a4c66e1cabcb4fd34a adds revision-aware GPU residency query. bbf1c3edf3774b22925a9e19e012088242b2b785 adds bounded reconciliation of desired CPU bricks into pending uploads after GPU eviction. Caller invokes reconcile before upload. If desired working set exceeds GPU capacity, repeated eviction/thrashing remains possible; admission policy and prioritization pending. No builds/tests or main merge. Next: hybrid ray generation.
