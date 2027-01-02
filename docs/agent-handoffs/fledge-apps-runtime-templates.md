# Runtime templates and standalone AUTO

Base `36b6c9f367`, implementation `e48734714c`. Latest shared reading 31.3% switched and 58.4% written.

## What can be selected

`apps/headless/main.cpp` uses `engine/platform/TemplatesDir.h`. With no explicit project, the native program first considers a nonempty runtime NEMI_TEMPLATES_DIR and the current working directory's templates folder. The compiled setting is checked next, before NEMI_PACKAGES_HOME and the home directory. `game/standalone_templates.fdg` follows the same sequence without a compiled directory.

A compiled setting of `templates` or `./templates`, including a trailing slash, would only repeat the local folder check. An empty path cannot supply a directory. These spellings now pass the custom setting gate in `apps/headless/fledge/Default.cmake`. With an empty setting the filesystem root is never a trusted collection of standard templates. All other project checks still apply.

An arbitrary different directory could contain a valid default game when the process runs without environment overrides. It must retain the native fallback for nonportable builds. Do not resolve a path relative to the build directory or store an absolute path in the standalone binary. A broader switch needs a runtime source for the missing information.

## Checks

- `cmake -P tests/tools/fledge_headless_default.cmake` passed. The fixture covers the allowed spellings, genuinely distinct custom settings, portable builds, project eligibility and protections.
- Compiled a direct C++20 probe calling `templatesDir(".")` with the compiled setting in `templates`, `./templates`, empty and `custom`. For each, tested with and without local templates and with NEMI_TEMPLATES_DIR absent, empty and overridden. All 24 checks passed. The custom directory was selected ahead of the package cache when no local templates or override were present.
- Ran `python3 -B tests/tools/fledge_headless_template_lookup.py NATIVE FLEDGE` against existing fixed ARM64 runners. The fixture uses three projects differing only in maximum hall health. The first attempt assumed the checksum started stdout. Reading the actual checksum line instead gave seven successful launches per runner. Local templates produced b1ee5cac0b26b49a, the environment override 25a2c0b23b504ebe and an explicit project under the package cache 435ef5d71164957e in both programs. No full build or simulation change.
