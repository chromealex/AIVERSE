# reflection-probes — initial handoff

Owner: rendering (branch museum/probes, from feature/material-showcase-20261129)
Architecture/API: engine/render/ReflectionProbes.h (data, JSON, GPU-free math),
ReflectionProbeShaders.h (model GLSL/MSL + prefilter), Renderer3DProbes.cpp (bake, binding);
Renderer3D::setReflectionProbes / rebakeReflectionProbes / reflectionProbeStats.
Stage handoff with SHAs, tests and next steps: docs/handoffs/museum-probes-2026-11-29.md.
