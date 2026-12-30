# Stage standalone project controllers independently of native installers
Apps, claude/project-thread-85kgdi.
Implementation 656be865c4.


The C++ runner relies on linked AIControllers factories. Standalone
projects already register the same policies via project_ai.fdg and
stage_ai_modules. Automatic selection used to reject even an AI-only
project. The data check now admits the two known Fledge bindings in any
combination and checks their actual identities at build time. An AI policy
does not satisfy nativeModules. Unknown native inputs or linked project
modules still prevent AUTO.

CTest fledge_headless_data passed 1/1 in 35.14 seconds. It covers AI alone,
AI with Pulse, the native installer alone, stale bindings and introduction
of C++ factories. A separate external Twin Valleys fixture with only the
Bunker Wars AI policy and its decision modules selected the standalone
target and passed nemi_headless_data_check. Its build and full matches
are separate from this configuration test. Next compare profile results
and resumed matches with the existing controller acceptance suite.
