# Gaussian scans G7 · 2026-12-16

Resumed claude/project-thread-gn64qd after checking its remote tip 0ca3cacdf1.
Merged origin/main by fast-forward to 7801d63e4ed630f5ea8826b25b5687ffc54d5609.
The earlier G6 work is present there. Plan and coverage live in docs/splats.md
and docs/features/gaussian-splat-scenes.json. The roadmap remains in progress.

Implement static glTF and GLB scan decoding using the engine JSON reader, base64
codec, shared glTF routines and SplatCloud. Cover valid files, scene traversal,
malformed attributes and bounds in the importer tests, and expose scan discovery
to the existing CLI and Studio/MCP paths. No ECS representation or save changes.
Implementation tests and CI not run at planning time.
