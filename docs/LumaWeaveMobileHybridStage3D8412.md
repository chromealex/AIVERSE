# Stage 3D.8.4.12

Commit 55ee791cfc8d8d23ec6c375d4f953c6daab2fcc9 adds transactional CPU BVH refit with matching world/region, monotonic tick, ordered identities, nondecreasing revisions and unchanged bounded membership. Copies tree before updating all bounds bottom-up; linear full refit, not sparse dirty-node refit. Host must validate revision semantics. Adaptive quality rebuild, GPU streaming, signed atlas and native integration pending. No builds/tests or main merge.
