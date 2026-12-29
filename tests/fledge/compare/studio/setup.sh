#!/bin/bash
# Makes a work folder of these programs: setup.sh WORK_FOLDER BUILD_FOLDER. The build folder is one of the whole engine for Linux with Studio in it,
# for its headers that are made. Nothing here is part of the build of the engine.
set -e
tree=$(cd "$(dirname "$0")/../../../.." && pwd)
mkdir -p "$1"
work=$(cd "$1" && pwd)
build=$(cd "$2" && pwd)
cp -r "$(dirname "$0")"/. "$work"/
grep -rlF -e '$NEMI_' -e '$HOME' "$work" | grep -v -e 'setup\.sh$' -e 'README\.md$' | while read -r f; do
	sed -i -e "s#\$NEMI_TREE#$tree#g" -e "s#\$NEMI_COMPARE#$work#g" -e "s#\$NEMI_BUILD#$build#g" -e "s#\$HOME#$HOME#g" "$f"
done
