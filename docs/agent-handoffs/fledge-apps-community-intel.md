# Standalone community host on Darwin x86_64
Apps, claude/project-thread-85kgdi.
Implementation da926e5157.


Compared CommunityLlmHost.cpp with the CMake x86_64 Fledge target. The SDK
uses 64-bit inodes. The first FFI attempt failed FDG0009 on dollar-suffixed
symbols. Bind the explicit fstat64 and fstatat64 entry points on Intel only.
Other architectures retain their previous ABI.

tests/tools/fledge_community_host.py passed with both executables under
Rosetta. Each replayed the other's dialogue, strategy and combined records.
Both queued work at tick 162, removed expired work by 180 and rejected
bad checksums. No provider or network was used. AUTO and community CTest
passed 2/2 after enabling the deterministic default. Keep the existing
override and float default. The Intel spool module suite itself was not
run. Next check script logging during a normal match.
