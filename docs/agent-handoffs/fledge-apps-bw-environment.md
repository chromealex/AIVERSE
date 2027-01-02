# BW hill and weather queries

Implementation 162674b913.

Compared game/bw_ai_environment.fdg with BwAIWorld.cpp fill, kothScore, kothMax and blizzard. Mode scores take priority, then trigger variables, then the team score. Weather config overrides the fallback trigger even when the weather state is absent. The first check caught a nested environment definition. Using environment_def and renaming the slot argument removed the error and a literal placeholder warning.

One staged interpreter scenario passed in fixed and float with team scores, repeated player placeholders, trigger overrides and weather configuration. Native replay remains pending. Next wire the callbacks into the seat. Before landing 31.3% switched, 56.0% written.
