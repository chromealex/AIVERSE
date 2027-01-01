#!/usr/bin/env bash
# Host checks of the WebGPU web backend (docs/webgpu.md): project web graphics settings,
# Studio card logic. Browser checks (tools/webgpu/smoke.mjs, record_misses.mjs, compute-gpu-web.html) need a web build.
set -euo pipefail
out="${TMPDIR:-/tmp}"
[ -z "${FLEDGE:-}" ] || python3 tools/fledge/module_tests.py wgsl_pack   # the reader of the WGSL pack, with a Fledge compiler
bash tools/fledge/object.sh "$out/nemi_fdg.o"
bash tools/fledge/object.sh "$out/nemi_editor_fdg.o" editor
c++ -std=c++20 -Wall -Wextra -Werror -I. tests/webgpu/web_graphics_settings.cpp apps/editor/fledge/BuildSettings.cpp engine/data/Json.cpp engine/core/Fixed.cpp "$out/nemi_fdg.o" "$out/nemi_editor_fdg.o" -o "$out/nemi_web_graphics_settings"
"$out/nemi_web_graphics_settings"
(cd apps/studio-web && node --experimental-strip-types --test tests/buildWebGraphics.test.mjs)
