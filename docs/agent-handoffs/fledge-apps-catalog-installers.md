# Catalog simulations alongside Fledge installers

Implementation 05c5b87bfb.

Base 1acf50761a. Progress was 31.4% switched and 58.5% written.

The compatibility host in apps/headless/main.cpp loads simulation sources independently of project registration. In the standalone build, Program.cmake already stages project_native.fdg and project_ai.fdg independently of headless_rules. The catalog check nevertheless refused every native directory. tools/fledge/headless_data.py now applies its existing exact file allowlist, installer presence check and catalog hashes together. Explicit lab-only checks retain their original contract. Unknown factories and unported scripts still require the compatibility runner.

tests/tools/fledge_headless_catalog_auto.py passed against the pinned checkout and templates. Both numeric modes selected standalone. A same-time helper edit failed the build check, removing the required installer rejected the project, and adding a native CMake factory selected the compatibility runner. With --match and the template root the staged Pulse project, default AI provider and real boss script installed nine handlers, advanced the counter through 22 ticks and agreed on eight ticks after a fresh restore in fixed and float (one test each). This exercises the staged modules, not a separate packaged CLI. Next compare against a project-specific native build.
