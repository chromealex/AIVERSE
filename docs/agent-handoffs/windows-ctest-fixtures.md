# Windows CTest fixtures

Build owner. Branch `codex/windows-ctest-fixtures` at `affc2c4b13399ef2a48d1397e686e646b932b2d8`.
[First main run](https://github.com/chromealex/AIVERSE/actions/runs/49716274626/job/153162082558),
[second main run](https://github.com/chromealex/AIVERSE/actions/runs/49721831810/job/153226038236)
and [#565](https://github.com/chromealex/AIVERSE/actions/runs/49755269159/job/153276405442)
all failed speech_mcp on a non-ASCII write, online_mcp on a JSON read,
online_backend on removal of a busy SQLite file and video_clip_ops
at the 60-second subprocess limit. Test explicit UTF-8, scoped connections
and a clip-only batch timeout inside the existing 600-second CTest budget.
No changes to runtime code, MCP operations, assertions or credentials.
