#!/bin/bash
# Brings the commits of this branch to the shared branch of the port: merge, generated files, syntax of what the branch changed, push.
# `FLEDGE=... tools/fledge/land.sh [TARGET]`. A conflict outside of the generated files stops it: solve it, `git commit`, start it again.
set -eo pipefail
cd "$(dirname "$0")/../.."
target=${1:-claude/project-thread-85kgdi}
[ -z "$(git status --porcelain)" ] || { echo "commit your work first"; exit 1; }

for try in 1 2 3; do
	git fetch -q origin "$target"
	if ! git merge -q --no-edit FETCH_HEAD; then
		git diff --name-only --diff-filter=U | grep '/generated/' | while read -r f; do git checkout -q --ours -- "$f" 2>/dev/null && git add "$f" || git rm -q --cached "$f"; done || true
		if [ -n "$(git diff --name-only --diff-filter=U)" ]; then git status --short | grep -E '^(UU|AA|DU|UD|AU|UA)'; exit 1; fi
		git commit -q --no-edit
	fi
	python3 tools/fledge/generate.py | tail -1 | cut -c1-300
	git add -A engine
	git diff --cached --quiet || git commit -qm "Generated files of the merged parts"

	# What this branch brings, and the header that all of it reads.
	{
		git diff --name-only --diff-filter=d FETCH_HEAD HEAD -- 'engine/fledge/*.cpp' 'engine/*/fledge/*.cpp' 'tests/fledge/*.cpp' | sort -u
		ls engine/fledge/generated/nemi_fdg*.c
	} | xargs -P "$(nproc)" -I{} bash -c '
		case {} in *.c) gcc -std=gnu11 -fsyntax-only -w {} ;; *) g++ -std=c++20 -fsyntax-only -w -I. -Iengine -isystem third_party -isystem third_party/box3d/include {} ;; esac' ||
		{ echo "syntax: not pushed"; exit 1; }
	if git push -q origin "HEAD:refs/heads/$target"; then git log --oneline -1; exit 0; fi
	echo "somebody pushed in between: again"
done
exit 1
