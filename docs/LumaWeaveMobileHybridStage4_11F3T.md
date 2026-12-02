# Stage 4.11F.3T

69f689846a4bba4b950d6d9c7a0944a1f36304ea adds explicit resource owner for eight compute pipelines, reusable storage buffers, logical memory cap, fence-gated light uploads/shutdown and monotonic frame budget. Charges full pair capacity per step conservatively. Uses direct dispatch only; indirect optional path remains external. Caller owns stable input revisions, actual light count, ordered submissions and runtime lifecycle. Zero-light handling, spatial culling, per-snapshot fences and DdgiHost integration remain pending. No builds/tests or main merge.
