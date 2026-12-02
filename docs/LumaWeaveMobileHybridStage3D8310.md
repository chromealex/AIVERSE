# Stage 3D.8.3.10

Commit d0b33d41b31c6fe5969f5c2540564244cb62f598 adds completed-tick gravity sampling callback, world/local acceleration conversion and optional normalized down vector for nonzero gravity. Requires orthonormal regional frame and immutable physics snapshot. Gravity does not mutate geometry revisions. Native PHYSIS producer and GPU integration remain pending. No builds/tests or main merge.
