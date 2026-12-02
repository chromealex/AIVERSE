# Stage 4.6

090e97c83f6b8a35113e41319f787b91fd4ab90b adds CPU callback-based unsigned clearance relocation with at most 19 samples, 3 iterations, 0.15 spacing step and 0.45 spacing offset limit. Unknown samples do not authorize moves. Unsigned clearance cannot establish inside/outside or guarantee escape from geometry. No GPU offset upload, history invalidation on movement or ray generator integration yet. No builds/tests or main merge. Next: integrate offsets and classification.
