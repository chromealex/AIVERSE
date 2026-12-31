# Standalone installations with a custom template directory

Base a02abb8cbf. Registration 82374f2bc3, implementation d461b18691.

TemplatePackages.cmake defines NEMI_TEMPLATES_DIR for native tools only
when neither NEMI_PORTABLE_PATHS nor NEMI_HEADLESS_ONLY is set.
TemplatesDir.h can consult that compiled fallback. The Fledge entry
uses standalone_templates.folder at runtime. C-only configurations had
been rejected even though no compiled fallback exists in this build.

The default matrix and tests/tools/fledge_headless_only.py passed.
Configured the production root in both numeric modes with a custom
location containing spaces, portable paths off and no C++ compiler.
Checked the six C translation units and the absence of an installation
definition in the compile commands. An unrelated Pulse registration
still fails. Ordinary desktop builds with custom compiled fallbacks
continue to require the native host.

tests/tools/fledge_headless_template_lookup.py compared the existing C++
and Fledge binaries in both numeric modes. Local, empty, override and
explicit selection agreed. Rebuilt float headless with the custom template
directory, NEMI_HEADLESS_ONLY enabled and NEMI_PORTABLE_PATHS off.
The project hook comparison passed all six scenarios with eight repeats.
Next check additional installed template layouts as they become available.
