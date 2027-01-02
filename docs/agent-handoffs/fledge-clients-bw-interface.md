# BW project contracts

Implementation 6118da162c.

Reviewed the four remaining native interface files against the Fledge
project. BwAI.h declares configuration, ordered enums, profiles, map
triggers, battle rows and the archived controller. The previous port
covered lookup by name but not bwSkillName. The new reverse function
uses the same 37 names as lookup. The US spelling IncreaseDefense maps
to IncreaseDefence. Out-of-range values return the native question mark.

BwAIInternal.h defines the context used by the six already ported source
files. The controller now constructs their hosts directly. BwAIFledge.h
passes typed battle records, routes and state to the game planners. The
Fledge world builder supplies these types directly without the C call.
BwAIModule.cpp installs an empty module. The project installer admits its
explicit id, version and config, and project_ai supplies its controller.

Compared the names with kSkillNames in BwAISkills.cpp in order. Staged
the actual project AI and native installers with the pinned compiler.
All 15 bw_ai module suites passed, 51/51 fixed and 51/51 float including
the explicit installer, skill round trip and controller continuation.
The compiled four-match checks are in fledge-apps-headless-bw-finish.md.
These interfaces now wait for native callers. No native file was removed.

The old C++ full match still cannot be built against the current GameCore.
Keep that limitation distinct from the original algorithm acceptance
checks. Next verify selection through the public CMake project directory.
