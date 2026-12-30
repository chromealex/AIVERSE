# Registered controller input and delivery ticks

Implementation afc3c39d16.

BwAIWorld.cpp uses the actual tick returned by Simulation::submit for pending reservations. BwAI.cpp consumes executedCommands. The previous outside.simulation_submit only queued a command and returned zero. Headless, twin runs and restored continuations now lend the registered seat a Turn with match_run.submit and the active command history. The C bridge and builtins retain their existing entry point.

A registered test controller submitted once with delay 3, observed execution and the next sequence. Interpreter results in fixed and float were 5/5 registered bots, 4/4 project AI, 2/2 sidecar, 1/1 restore, 1/1 copy-on-write. Pinned check passed nemi_game_fdg and headless_cli in both modes. Native build pending. Next exercise the real BW controller through the same entry. Before landing 31.3% switched, 56.0% written.
