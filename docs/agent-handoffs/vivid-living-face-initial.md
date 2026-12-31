# VIVID 6.0.0 facial responses

Branch feature/vivid60-nobody, base 675baf33fc. Reference https://github.com/EddizEge/nobody (MIT).
Use the existing actor identity, face shape, expression channels and appearance schema. Do not import portrait measurements.

1. Sample age 8–90 on existing head controls. Check continuity, unchanged topology, neutral defaults and distinct identities.
2. Connect touch and muscle actions to shared tissue physics. Check release and recovery on fixed ticks.
3. Drive local skin colour, creases and pores from pressure and expression. Compare matched frames.
4. Verify eye optics and anchored hair across ages, expressions and LODs.
5. Feed PHYSIS and LIQUA samples to heat, frost, wind and wetness responses. Test drying and reset.
6. Verify Creator, MCP, profile reload, InputFlow and HTML5 cold/warm interaction. Compare CPU/GPU, memory and frame times.

Registered docs/devlog/systems.json, docs/agents/feature-policy.json and docs/features/vivid-living-face.json.
Tests NOT RUN. The release tree lacks the engine Fledge build from the port branch. Check native exports first.
