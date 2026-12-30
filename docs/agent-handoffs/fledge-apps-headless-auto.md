# Recompute the standalone headless selection

Implementation fcdb6ee39f.

The previous boolean option froze the first configure's answer. Reusing
the directory for a different project could bypass the native registrar
in engine/game/native/Build.cmake. CMake now caches AUTO and evaluates
the project on each configure. Existing boolean values remain explicit.

Use NEMI_FLEDGE_SOURCE in the cache or environment. The compiler version
must match engine/fledge/generated/VERSION and the checkout must provide
the runtime codecs and vendor directory. No path is written to sources.
An incompatible checkout leaves AUTO on C++ and fails explicit ON.

Passed tests/tools/fledge_headless_default.cmake and all nine configurations
of tests/tools/fledge_headless_auto.cmake with the pinned checkout. These
cover a changed project, float, native code, both overrides, an unavailable
compiler and recovery with a cache path. The fixture generated an x86_64
float target. Compilation and cross-loading are separate checks. Next
check voxel playback and the RTS catalog before widening the allowlist.
