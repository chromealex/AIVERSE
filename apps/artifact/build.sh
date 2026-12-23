#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT: one script with the engine inside (aiverse.js) and the sample games next to it.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
build=$(cd "${1:?Pass the Emscripten CMake build directory}" && pwd)
mkdir -p "${2:?Pass the output directory}"
out=$(cd "$2" && pwd)
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
"$root/demos/shared/link.sh" "$build" "$work/engine.js" "$here/main.cpp" \
    -sINITIAL_MEMORY=100663296 -sMAXIMUM_MEMORY=536870912 -sMODULARIZE=1 -sEXPORT_NAME=AiverseEngine -sENVIRONMENT=web -sINCOMING_MODULE_JS_API=canvas,wasmBinary,print,printErr,onAbort -sEXPORTED_RUNTIME_METHODS=UTF8ToString,stringToNewUTF8,HEAPF32 -sEXPORTED_FUNCTIONS=_main,_malloc,_free
python3 -I - "$here/player.js" "$work" "$out" "$root/CMakeLists.txt" <<'PACK'
import base64, gzip, pathlib, re, sys
player, work, out, cmake = map(pathlib.Path, sys.argv[1:])
version = re.search(r'project\([^)]*VERSION\s+([\d.]+)', cmake.read_text(encoding='utf-8'), re.S)
code = player.read_text(encoding='utf-8').replace('@VERSION@', version.group(1) if version else '0')
wasm = (work / 'engine.wasm').read_bytes()
packed = base64.b64encode(gzip.compress(wasm, 9, mtime=0)).decode()
text = '/* AIVERSE for one web page. https://github.com/chromealex/AIVERSE  Licences: THIRD_PARTY_NOTICES.txt */\n'
text += code + '\n' + (work / 'engine.js').read_text(encoding='utf-8') + f'\nAIVERSE.wasm="{packed}";\n'
(out / 'aiverse.js').write_text(text, encoding='utf-8', newline='\n')
print(f'wasm {len(wasm)/1e6:.1f} MB, aiverse.js {len(text)/1e6:.1f} MB')
PACK
cp "$here"/games/*.html "$out"/
sdk=$(dirname "$(command -v em++)")
cat "$build/notices/THIRD_PARTY_NOTICES.txt" "$root/LICENSE" "$sdk/LICENSE" \
    "$sdk/system/lib/libcxx/LICENSE.TXT" "$sdk/system/lib/libc/musl/COPYRIGHT" | tr -d '\r' > "$out/THIRD_PARTY_NOTICES.txt"
