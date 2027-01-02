# Compare actor configuration with the original reader on Apple x86-64
Apps, claude/project-thread-85kgdi.
Implementation f059ec04f7.


Compiled integer, number, vector and readConfig from
197aaa39a2^:engine/actor/ActorModule.cpp with the current dependencies
and the same Apple Clang flags as the deterministic test. Renamed the old
entry point and omitted obsolete unrelated includes. Compared the running
digest after each of 60,000 cases with ActorConfig.cpp and match_config.fdg.
Both traces matched byte for byte including the summary. 19,797 accepted,
40,203 rejected for 312 reasons. Final digest 9ef27e9f13541ace.

The native Apple x86-64 fixed reference includes five early checkpoints.
The previous d9e56cfe4124102b remains elsewhere. Rebuilt and ran CTest
fledge_match_config, previously failing, now 1/1 passed in 25.93 seconds.
The cause of the platform difference is unresolved. Next run the same
original reader on Linux and Apple arm64 before adjusting any other target.
