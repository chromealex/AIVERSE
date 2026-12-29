#!/usr/bin/env bash
# build.sh DEMO EMSCRIPTEN_CMAKE_BUILD OUT: links demos/DEMO/*.cpp with the engine libraries of the web client
# (nemibuild --target web, or ninja nemi_client) and puts the page next to it. DEMO_LIBS: more libraries of that build.
# DEMO_FILES: a folder the program reads as /content (index.data).
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
demo="$root/demos/${1:?Pass the demo folder name}"
build=$(cd "${2:?Pass the Emscripten CMake build directory}" && pwd)
mkdir -p "${3:?Pass the output directory}"
out=$(cd "$3" && pwd)
scenes=$(mktemp -d); trap 'rm -rf "$scenes"' EXIT
# The Fledge code of the scenes, with the flags of platform/cmake/Fledge.cmake.
(cd "$root" && emcc -std=gnu11 -O3 -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w -D__wasi__ -mno-simd128 -fno-lto \
    -ffile-prefix-map="$root"=. -c demos/shared/fledge/generated/nemi_demos_fdg.c -o "$scenes/scenes.o")
"$root/demos/shared/link.sh" "$build" "$out/index.js" "$demo"/*.cpp "$scenes/scenes.o" ${DEMO_LIBS:-} ${DEMO_FILES:+--preload-file "$DEMO_FILES@/content"} -sEXPORTED_RUNTIME_METHODS=UTF8ToString
python3 - "$out" <<'NAMES' # the loader of index.data keeps the folder of the build as a name: leave the file name only
import pathlib, sys
loader = pathlib.Path(sys.argv[1], 'index.js')
loader.write_bytes(loader.read_bytes().replace(f'{sys.argv[1]}/index.data'.encode(), b'index.data'))
NAMES
python3 - "$demo/index.html" "$root/demos/shared" "$out/index.html" <<'PAGE' # one page: the publisher pins only index.*
import pathlib, sys
page, shared, out = map(pathlib.Path, sys.argv[1:])
text = page.read_text(encoding='utf-8')
for mark, name, tag in [('<link rel="stylesheet" href="stage.css">', 'stage.css', 'style'), ('<script src="stage.js"></script>', 'stage.js', 'script')]:
    assert text.count(mark) == 1, mark
    text = text.replace(mark, f'<{tag}>\n{(shared / name).read_text(encoding="utf-8")}</{tag}>')
out.write_text(text, encoding='utf-8', newline='\n')
PAGE
sdk=$(dirname "$(command -v em++)")
cat "$build/notices/THIRD_PARTY_NOTICES.txt" "$root/LICENSE" "$sdk/LICENSE" \
    "$sdk/system/lib/libcxx/LICENSE.TXT" "$sdk/system/lib/libc/musl/COPYRIGHT" | tr -d '\r' > "$out/THIRD_PARTY_NOTICES.txt"
