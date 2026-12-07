# Issue #329 — checked Web upload status consolidation

Base 466bbd7bf0fe588d9d35eb63d0cc07d2167d19e2. Existing #297 already omits queries for the void updateTexture and per-frame createBuffer Web paths. GameClient enables deferred GLES shader builds before Renderer3D::init; #324 separately addresses non-KHR load scheduling.

Consolidate the two post-operation glGetError checks in checked Web texture-region uploads into one after unpack-state restoration. GL errors are sticky; both upload and restore failures still return false, with the existing combined error message. The prior drain, state-inspection check, final check, validation, unpack restoration and all native behavior stay intact. If multiple errors occur, the final query may report either; the call fails regardless, subsequent drain handles remaining flags. Do not remove creation/allocation status checks or rely solely on context-loss events: resource handles must not publish failed allocations. This saves one synchronous status query per checked Web region upload, not a measured wall-clock improvement.

Remaining work: instrument cold startup by query category, find resource-level transaction boundaries and measure on S7/Firefox; consider checked upload batch only with rollback/no publication of invalid resources. Native and actual browser checks pending; not a full resolution of #329. PR draft.
