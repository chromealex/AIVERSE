# Named timer callback syntax

Base 0794cdb93d. Implementation d7ee15e175. Shared progress.py
31.4% switched and 59.1% written.

In game/twin_syntax.fdg, project_function binds a callback argument to
project_arg, whereas project_body binds its parameter to game.tick().
Both return the index after end. project_name rejects keywords and the
sandbox's reserved identifiers. The game.after query is project-only.

Compared ScriptEngine.cpp lAfter and the timer dispatch before tick.
A native arm64 triggerlab copy (seed 1, workers 0, two seconds) verified
zero results from game.after, a copied table retaining n=3 after the caller
changed it to 5, a nested zero-delay timer, and nil for a missing payload.
Logged ticks 1, 2 and 20, checksum d7f6f879355f338d.

Fledge 7e23e18aa9 ran twin_after_syntax and twin_project_syntax,
4/4 per numeric mode including rejection from a native twin. Execution,
persistence and dispatch are a separate integration. No Ready change.
