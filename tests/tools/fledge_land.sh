#!/bin/bash
# Exercise the real join and syntax gate against a disposable local remote.
set -euo pipefail
script=$(cd "$(dirname "$0")/../.." && pwd)/tools/fledge/land.sh
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
git init -q --bare remote.git
git init -q work
cd work
git config user.name test
git config user.email test@example.invalid
git remote add origin ../remote.git
mkdir -p engine/fledge/generated tools/fledge
cp "$script" tools/fledge/
echo test > engine/fledge/generated/VERSION
echo 'int initial;' > engine/fledge/generated/nemi_fdg.c
echo 'from pathlib import Path
Path("engine/fledge/generated/nemi_fdg.c").write_text(Path("source").read_text())' > tools/fledge/generate.py
echo 'int base;' > source
git add .
git commit -qm base
git push -q origin HEAD:port
base=$(git rev-parse HEAD)
echo 'broken syntax' > source
git commit -qam broken
if bash tools/fledge/land.sh port >log 2>&1; then exit 1; fi
grep -q 'syntax: not pushed' log
test "$(git rev-parse origin/port)" = "$base"
echo 'int valid;' > source
git commit -qam valid
bash tools/fledge/land.sh port
test "$(git rev-parse origin/port)" = "$(git rev-parse HEAD)"
git diff --exit-code -- engine/fledge/generated
