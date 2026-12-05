# SpectraFX Functional Volumes — stage 1 (2026-12-04)

Branch: feature/spectrafx-functional-volumes-20261204.
Base: e171e29dcbd07ed2e21d6877d579ba1faf78cbf7.
Native source/fixture head: 556d58cafe9ad3cb3868e9c809c2f85867c20630.
Status: partial; no main merge.

Native source: engine/fx/SpectraFunctionalVolume.h exposed by SpectraFX.h.
Field::compile validates a fixed-capacity Definition atomically; sample evaluates
an arbitrary absolute time with a global transform/envelope and up to 64 timed
parts, smooth strength/size curves, periodic or one-shot lifetimes, compact
ellipsoid support and three noise detail tiers. Field::march is a bounded CPU
emission/absorption reference. No dense gas storage or texture dependency.
Up to 16 shared analytic masks (ellipsoid/box, inverted or inclusive,
feathered, timed strength and linear motion) can be assigned globally and to
individual parts; global and local references are intersected without double
application. Inactive masks are identity. Invalid mask references reject compile.
No ECS gameplay authority, external dependency, GPU or fluid solver introduced.

Example: examples/spectrafx/functional_fire.h. Test source:
tests/spectrafx_functional_volume_test.cpp. Covers time seek/repeat/gap,
outside support, invalid replacement, ray clipping, timed global and local masks.
Native CMake/CTest, compiler, GPU and Android acceptance NOT RUN. Fixture not
yet wired into CMake. No measured performance claim. Separate illustrative
offline Python ray-marched previews were delivered in chat; they do not
execute or validate this C++ source. Skill/catalog, versioned graph codec,
Studio/MCP, scene integration, GPU renderer, native visual captures and
device benchmarks remain open. Next: wire test, add asset/graph representation
and timed mask authoring (including function-local coordinate spaces and
optional SDF/texture masks), then RHI implementation. No publication or merge.
