# Check Linux templates against the installed catalog

Issue 262. Packaged MCP resolves its resources and uses the configured external templates. ARM64 CI records a backtrace if the ray-query regression fails.

Implementation paths: tools/release/test_release.py, CMakeLists.txt, .github/workflows/ci.yml.

Combined native and platform verification is pending.
