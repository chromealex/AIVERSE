# Optional Gather server registry

Implementation 779fc2bb35.

Compared CommunityServerExtension.cpp, ServerMatch.cpp and match_host. Pass --app server --server-extensions examples/native/universal_ai_gather/native/project_server.fdg to tools/fledge/build_battle.py. The project opts in, generic servers keep the empty registry. Only a dedicated room with the authored slots, matching file hash, private spool parent and configured advice may create a reference session. Closing the extension releases the pump and spool. The relay rejects 0x7ffe as reserved for live edits, as does the native server. This is not a working live provider path until the project resolves the command allocation.

Two community server, two confirmed-input and two server-session interpreter tests passed in fixed and float. The staging checker accepted netbot, server, battle and the project server entry. No listener, provider, native link or live relay was run. Next verify native server startup and teardown when builds resume. Progress 31.3% switched, 56.4% written.
