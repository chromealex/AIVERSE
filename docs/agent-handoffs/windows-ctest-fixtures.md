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

## 2026-12-16, first verification

Plan 17886701aad9228261aa877a2e6db4d50ad94f69.
Commit 0e180615fa94e967eee09447c6df5133410b0e06 on codex/windows-ctest-fixtures
uses explicit UTF-8 in tests/speech/{speech_mcp,fake_tts_provider}.py and
tests/online_mcp.py. tests/online/online_backend_test.py closes SQLite
handles on exit. tools/mcp/workspace_stdio.py has a keyword-only timeout,
60 seconds by default. tests/video/video_clip_ops.py requests 540 for its
four operations. All assertions and the CTest limit of 600 seconds remain.
No runtime, public API or save changes.

Mac tests with Debug tools and a prebuilt MCP server
- tests/online/online_backend_test.py passed the client, Lua and party
  scenarios after an initial server startup timeout. tests/online_mcp.py
  passed. The six changed Python files compiled and a mocked subprocess
  received 60 seconds by default and 540 on explicit request.
- tools/skills/audit.py --strict passed. tools/mcp/audit_registry.py
  timed out at startup twice. Real clip test pending.
- PYTHONIOENCODING=cp1252 python3 tests/speech/speech_mcp.py failed on
  speech_lines. The fixture now writes UTF-8 correctly, but the separate
  bake_lines.py process still writes raw Cyrillic JSON to a locale-dependent
  stream and encodes the provider input with the host locale. Next, fix
  those two pipe boundaries and rerun. Windows and Mac quick pending.
