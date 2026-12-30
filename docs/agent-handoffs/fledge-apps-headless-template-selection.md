# Keep the custom template fallback on automatic builds

Implementation a77aa005a2.

Without --project the two runners use skirmish. In nonportable builds
engine/platform/TemplatesDir.h can consult a directory from CMake after
the environment and ./templates. The standalone runtime cannot discover
an arbitrary custom installation from a different working directory.

Keep the previous native runner for AUTO when the cached directory is
different from the configure default. Portable builds did not use this
fallback. Explicit ON still needs NEMI_TEMPLATES_DIR at runtime for a
custom installation outside the search path.

The default selection matrix passed via cmake -P
tests/tools/fledge_headless_default.cmake for GNU, Clang and AppleClang
identifiers, including custom and portable selections. This is a selection
test only. Next verify runtime discovery with a relocatable installation.
