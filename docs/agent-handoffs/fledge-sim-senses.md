# Fledge port, area sim: what characters notice

Date: 2026-12-28. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-combat.md.

## Done

- `engine/fledge/senses.fdg`: all of `stepSenses` with the checks of rules, state and input. The tree of boxes that finds who is near is
  the one of the package `spatial`.
- `Senses.h` keeps its types and its functions. It writes rules, state and input into one row of words, Fledge asks back for lines of sight
  and for walls, and tells what is new. What a character goes on knowing keeps its memory. Saves are as before.

## Checked

- Old and new code in one program, both numbers, 2800 random games with broken rules, states and input among them: 0 differ, the
  questions about lines of sight and their order included.
- Speed: a tick takes 0.65 to 0.85 of the time of the C++ (`docs/fledge/sim.md`).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

`MatchObjectives.h`, `Perks.h`, then the smaller rules of `engine/mechanics`.
