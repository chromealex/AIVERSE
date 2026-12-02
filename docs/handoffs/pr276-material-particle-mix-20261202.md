# Particle-based material transitions on the trail

The previous root inspection capture at `2269b6d48` shows a diagonal sand/soil boundary. The two indexed surfaces meet exactly. Particle-scale albedo, normal and height still change together at one row of mesh edges.

Extend shared MACRO material authoring with two source materials, a surface-anchored particle scale and seed, and a coverage field. Individual resolved particles should inherit the chosen material. The demo supplies coverage across the shoulder, and native checks compare pure endpoints, intermediate coverage, camera motion and a second pair of materials. Compare the same free-flight root view with the original capture. Implementation and GPU acceptance pending.
