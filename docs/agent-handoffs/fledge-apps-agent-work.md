# fledge-apps, stage 39: the agent of the wizard

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-tool-install.md, target `6.0.0`.

`agent_work.fdg` (`AgentWork.h`) of `apps/editor/fledge` writes the task for the agent and reads the lines of Claude Code and Codex.
`WizardAgent.cpp` keeps finding, starting and stopping the program. `game_data.fdg` has `tree`: one value of a scanned document as nodes.

Old and new code: 60 000 random lines and 2000 tasks, 0 differences; a line takes 2.0 us, before 2.2. For this the old code cut the prefix
`mcp__nemi__` at its real length: since the engine's new name it cut five letters of the tool's name too, and a short name showed the raw line.
The new code shows the name right.

Run here: tests/fledge/editor_agent_work.cpp by hand. Not run on this commit: the full build, nemi_tests, a real agent.

Next step: the report of a pack, layers of `MapDoc`.
