# Medical SDK 0.1 — physical-units

2026-12-03 · feature/medical_sdk · base aee776cb1a44b2a477faedeb3b0025fe068ec102

One active capability, shared Fixed arithmetic. Physics roadmap and delivery policy own physical-units. No new ECS state, solver or package. Scope and acceptance in docs/medical-sdk-plan.md, exact files in docs/features/physical-units.json. API proposal uses explicit unit tags and checked Q47.16 conversions. Preserve Fixed and all existing wire formats. Primary risks are overflow and resolution loss. Native tests and CI NOT RUN at planning time. Next implement 0.1 and test reference pairs, invalid dimensions and limits.

Planning commit e1eb3039443386a9097718d21b5187dc4ae187eb on feature/medical_sdk added docs/medical-sdk-plan.md, docs/devlog/systems.json roadmap, docs/agents/feature-policy.json, docs/features/physical-units.json and this handoff. Python count found 40 unique module rows. Python 3.8 scaffold failed on Path.is_relative_to, Python 3.12 scaffold succeeded. No runtime changes or CI.
