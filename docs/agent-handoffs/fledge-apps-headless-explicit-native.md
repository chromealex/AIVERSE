# Explicit project-native directory in headless AUTO

Base `212490f4aa`. Implementation `54f466f05b`. Last reading before integration was 31.3% switched and 58.3% written.

## Native comparison

`engine/game/native/Build.cmake` resolves the native source directory before root CMake selects the headless target. It used to reject every explicit path lacking CMakeLists.txt. A valid Fledge-only directory must contain no such file. The native registry is configured later by nemi_native_configure, which loads CMakeLists.txt, generates the factory registry and attaches project modules to C++ hosts.

An explicit directory can wait for that final decision only if it is exactly the project's native directory, headless is enabled and at least one of project_native.fdg or project_ai.fdg exists. The existing external-project validator still checks directory entries, links, game documents, scripts and maps. The final decision requires both the validated-project property and the build-time input guard. A changed directory or additional registered C++ factory fails configuration. A regular C++ project with its CMakeLists.txt goes through the native registry as before. No simulation or per-tick code changed.

## Evidence

- `python3 -B tests/tools/fledge_headless_native_dir.py "$PIN"` passed with Fledge 1.0.0 (`7e23e18aa9`). The small CMake fixture includes both the actual native registration macro and the headless selector. Fourteen configurations reused one cache. AI-only, combined float and installer-only projects selected Fledge. The combined project also ran nemi_headless_data_check. Empty and unrelated directories, an additional registered factory, a loose C++ file, an invalid second map, explicit OFF, protected content, hot reload and a missing compiler were refused. A real CMake factory selected the C++ host with create_local in the generated registry. Reverting to installer-only selected Fledge and left no stale registry.
- `python3 -B tests/native_project_build.py` passed native isolation, cache reset and gRPC module checks.
- `cmake -P tests/tools/fledge_headless_default.cmake` passed the default checks.

These were configuration and input checks. No full executable build was run. At integration, check the root target with an external Fledge project specifying its exact native directory.
