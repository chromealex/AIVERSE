# Stage 2E.30

49a302aa550b49b6a066e8a4d637855e294169a2 integrates TraceResolutionGovernor into HybridCoordinator. observeFrame accepts one completed-frame timing and thermal observation; acquireAdaptive derives ceil-divided trace extents and uses existing budget/fence-gated allocation. Governor resets on shutdown. Shared device-wide resolution policy is intentional for now. Host must supply real timing and thermal signals; no native host call sites yet. Fused guided composite remains pending. No builds/tests or main merge. Metal/Vulkan share the policy.

## Additional governor
Commit 1eddae83e7ae556f33d88d745cbad6005b948c76 adds portable ResolutionGovernor, 100/75/50/33/25 percent tiers, EMA and thermal/memory pressure admission. Host must supply unique completed GPU samples. Native wiring and validation of this additional controller remain pending; no tests run in this stage.
