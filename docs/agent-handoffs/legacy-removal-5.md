# Legacy removal 5.0 · L1

Owner build. Continued the release plan on claude/project-thread-3z25bf.
Merged origin/main 5e16bb0805 as 2fbe0779f0f1a2c11bb2ba7ecf8db2fbb199b065.
The only conflict was the generated site feed. Regenerated it and checked
294 entries with zero errors. No competing branch, open PR or active
checkout changing the selected targets was found. The old local Studio
legacy branch dealt with opening document types in November.

Remove deprecated build target aliases and replace them in real CMake
link declarations during project migration, preserving unrelated names.
Retire two Vulkan A/B environment overrides and use the existing production
default for every pass. Names in the ECS authority migration, the old editor,
InputFlow host fallbacks, WebGPU experiments and the legacy-models module
are out of this stage. No new simulation or bulk GPU algorithm.
Paths and remaining checks are in docs/features/legacy-removal-5.json.
