# Medical SDK 0.1 — physical-units

2026-12-03 · feature/medical_sdk · base aee776cb1a44b2a477faedeb3b0025fe068ec102

One active capability, shared Fixed arithmetic. Physics roadmap and delivery policy own physical-units. No new ECS state, solver or package. Scope and acceptance in docs/medical-sdk-plan.md, exact files in docs/features/physical-units.json. API proposal uses explicit unit tags and checked Q47.16 conversions. Preserve Fixed and all existing wire formats. Primary risks are overflow and resolution loss. Native tests and CI NOT RUN at planning time. Next implement 0.1 and test reference pairs, invalid dimensions and limits.
