#!/bin/sh
# setup.sh WORK BUILD [OLD]: copies the programs that compare the editor in Fledge with its C++ into the folder WORK and puts the places in.
#   BUILD  a build folder of this checkout made with Ninja, with nemi_editor_core and nemi_editor_scene_adapter_tests built
#   OLD    a checkout with the C++ to compare with; without it this checkout, whose C++ stays until its callers move
# FLEDGE is the compiler of engine/fledge/generated/VERSION. Then: README.md.
set -e
[ -n "$FLEDGE" ] && [ -n "$2" ] || { sed -n 2,6p "$0"; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); new=$(cd "$here/../../../.." && pwd)
mkdir -p "$1"; work=$(cd "$1" && pwd); build=$(cd "$2" && pwd); old=$(cd "${3:-$new}" && pwd)
source=$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "$build/CMakeCache.txt")
for f in "$new"/apps/editor/fledge/*.fdg "$new/apps/editor/fledge/game"; do ln -sfn "$f" "$work/$(basename "$f")"; done
rm -f "$work/nemi_editor_fdg.fdg"
cp "$new/apps/editor/fledge/fledge.toml" "$new/apps/editor/fledge/fledge.lock" "$work/"
cp -r "$here"/operations/raidgame "$work/"
for f in "$here"/*.sh "$here"/journals/* "$here"/headless/* "$here"/parts/* "$here"/operations/*; do
	[ -f "$f" ] && [ "$(basename "$f")" != setup.sh ] || continue
	sed -e "s#@WORK@#$work#g; s#@OLD@#$old#g; s#@NEW@#$new#g; s#@SOURCE@#$source#g; s#@BUILD@#$build#g; s#@HOME@#$HOME#g" "$f" > "$work/$(basename "$f")"
done
echo "export FLEDGE=$FLEDGE" > "$work/env.sh"
