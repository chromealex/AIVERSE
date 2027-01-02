# Optional headless AI policy module

Implementation e6eecc6c4a.

Base `8c0fb8252f`. The latest integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the existing `--native` staging in `tools/fledge/build_battle.py`,
the project directory selection in `engine/game/native/Build.cmake` and
the dependency list in `apps/headless/fledge/Program.cmake`. Previously
the standalone runner could replace the project installer alone. The
new `--ai` argument accepts an existing .fdg file only with
`--app headless`. The builder copies it into the temporary package as
`project_ai.fdg`. Without it the engine module supplies an empty list
of project policies and the built-in controllers remain available.

CMake watches `project_native.fdg` and `project_ai.fdg` independently
in the selected native directory. Both feed the custom command inputs
and the generated binding key. Adding or removing either file changes
the selected set. Community builds still clear project arguments.
The deterministic headless test list includes
`fledge_headless_ai_staging`.

`python3 -B tests/tools/fledge_headless_ai_staging.py` passed 2/2.
The test exercises the CLI through source staging, substitutes the
compiler location and version response, and stops before staging the
entry point. It checks four combinations of project files, preservation
of the defaults, paths containing spaces, and seven rejected inputs or
targets. No fetch, Fledge compilation, CMake configuration or native
execution was performed. Next build a project providing policies,
exercise controller selection, remove the override and verify the
rebuild returns to the generic policy list.
