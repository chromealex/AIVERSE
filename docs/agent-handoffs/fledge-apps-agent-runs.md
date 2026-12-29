# Fledge, apps: stage 55, the journal of MARKUP about work of agents

- `apps/editor/fledge/agent_runs.fdg`: what a record of a run may hold, its text (versions 1-4), addresses of GitHub, stamps of frames,
  states, additions (an address, a picture, a verdict) and taking parts away.
- `apps/studio-native/StudioMarkupAgentJournal.h` keeps the files of the journal (397 lines before, 250 now). C++ side:
  `apps/editor/fledge/AgentRuns.{h,cpp}`. The test `markup_agent_journal` links `nemi_editor_fledge`.

Compared outside of the tree with the C++ from before: 12000 random runs, damaged records, addresses and chains of changes on disk; every
answer and every message is the same. Times before and now: writing a record 1.08 and 1.27 us, reading 1.16 and 1.81 us, an address 0.039
and 0.043 us. Reading and writing are a little slower; each comes with reading or writing a file, so nobody waits for it.

Run: the 164 checks of `markup_agent_journal`, linked by hand. Not run: the full build, CTest, Studio (`StudioHost.cpp`, `StudioSession.cpp`
were not compiled), Windows, macOS.

Next: other rules of the editor and `tools`.
