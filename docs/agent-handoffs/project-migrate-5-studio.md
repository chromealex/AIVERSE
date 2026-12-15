# Studio project migration · 2026-12-16

Owner build, project-migrate-5. Continued claude/project-thread-3z25bf from
05b3d99f36 after merging origin/main at 7801d63e4ed630f5ea8826b25b5687ffc54d5609.
The previous owner documented P0 in project-migrate-5-initial.md.
No active branch or PR for the Studio wizard was found. ECS E4 and Lua
are separate work. The Studio plugin compatibility change follows separately.

Use the CLI and MCP migration planner for one file-by-file preview per
legacy project. Require explicit confirmation, the same native workspace
lifetime and unchanged edits. Apply through the editor document journal.
Keep map edits, Play, collaboration, builds and hosted agent activity safe.
See docs/features/project-migrate-5.json for planned paths.

Baseline MCP registry audit against the matching 7801d63e4e code passed.
project_migrate is registered. Runtime mutation and Studio checks pending.
