#pragma once
// Metal (MSL) shader text is used only by the Metal backend on Apple platforms.
// Web builds replace each wrapped string with an empty literal, so the wasm does
// not carry Metal source it can never compile (issue #332). Packaged Release
// clients of the other non-Apple platforms (Android, Windows, Linux) do the same
// when the build defines NEMI_STRIP_FOREIGN_SHADERS (CMake NEMI_RELEASE_SIZE,
// docs/build-size.md). Other native builds (editor, tools, tests) keep the text
// unchanged. Wrap a string literal, or a run of adjacent literals and string
// macros; NEMI_MSL_* text macros are wrapped at their definition.
//
// NEMI_MSL_SOURCE_KEPT is 1 when the text is kept: code that holds Metal source
// outside the wrapper tests it with #if instead of a platform macro.
#if defined(__EMSCRIPTEN__) || (defined(NEMI_STRIP_FOREIGN_SHADERS) && !defined(__APPLE__))
#define NEMI_MSL_SOURCE_KEPT 0
#define NEMI_MSL_SOURCE(...) ""
#else
#define NEMI_MSL_SOURCE_KEPT 1
#define NEMI_MSL_SOURCE(...) __VA_ARGS__
#endif
