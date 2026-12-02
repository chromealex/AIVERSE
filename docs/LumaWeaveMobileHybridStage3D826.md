# Stage 3D.8.2.6

Commit 69066bf5ba067bc70a057da65114b4683decc78f adds adaptive two-sided surface distance upper-bound certification using BVH nearest queries and Lipschitz subtriangle bounds. Bounded samples, visits and subdivision depth; rejects unproven tolerance. Caller must supply BVHs matching exact input surfaces and conservative numeric error including subdivision arithmetic. Offline reference only; potentially expensive and loose for identical large triangles. No certificate persistence, native STRATA cook integration, archive reader or tests yet. No main merge.
