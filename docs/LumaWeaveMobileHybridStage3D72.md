# Stage 3D.7.2

Commits 9215b2a6f1be4c28ad30f756f5cb162b429c2736 and df39a0b7bdde08c6566f2eab804a8d09e3862e7d add optional CPU and GPU BVH distance truncation. CPU defaults to infinity; GPU limits.y stores positive float radius bits, zero disables truncation. Host must supply matching finite radius for local dirty invalidation, validate GPU uniform and invalidate cached data when radius changes. Empty BVH and exhausted traversal still unknown. No ECS event integration, automatic radius configuration or tests yet. No main merge.
