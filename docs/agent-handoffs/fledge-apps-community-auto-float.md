# Default to the Fledge community host on both macOS numeric modes
Apps, claude/project-thread-85kgdi.
Implementation 7f244f5be7.


Compared CommunityLlmHost.cpp, Replay.cpp and five paired recordings
with the Fledge host. The float reader must reject a different build.
See fledge-sim-community-float.md for standalone and cross-build runs.

Reconfigured with the explicit community setting unset. Checked the
generated Fledge build rules, executable architectures and absence of
a cached override. CTest fledge_community_host and fledge_headless_auto
passed 2/2 on arm64 and 2/2 on x86-64 in float mode. The selection suite
also checks the OFF override and reuse of the same cache. A separate
root fledge_headless_auto passed. Concurrent temporary test modules
caused redundant glob reconfigurations during the builds.

Retain the explicit opt-out. Linux still needs the two-host comparison
before changing its default. No external provider was used.
