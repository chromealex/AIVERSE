#!/bin/bash
# Brings the commits of this branch to the shared branch of the port: merge, syntax of what the branch changed, push.
# `FLEDGE=... tools/fledge/land.sh [TARGET]`. A conflict in a source file stops it: solve it, `git commit`, start it again.
#
# Generated files stay as they are on the shared branch, so that branches do not meet in them. The checks run with new ones that are not pushed;
# the core thread makes and pushes them before each build of the whole. `GENERATED=1` pushes them too.
set -eo pipefail
cd "$(dirname "$0")/../.."
target=${1:-claude/project-thread-85kgdi}
# Bash 3.2 on macOS has no mapfile. Read into the same array on every join.
read_generated_dirs() {
	local dir
	made=()
	while IFS= read -r dir; do made+=("$dir"); done
}
jobs=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 1)
read_generated_dirs < <(git ls-files '*/fledge/generated/VERSION' | xargs -n1 dirname)
[ -z "$(git status --porcelain --untracked-files=no -- . "${made[@]/#/:!}")" ] || { echo "commit your work first"; exit 1; }
git checkout -q -- "${made[@]}"

join() {
	git fetch -q origin "$target"
	read_generated_dirs < <(git ls-files "*/fledge/generated/VERSION" --with-tree=FETCH_HEAD | xargs -n1 dirname | sort -u | while read -r d; do ! git cat-file -e "FETCH_HEAD:$d" 2>/dev/null || echo "$d"; done)   # a new library of this branch stays
	local before; before=$(git rev-parse HEAD)
	git clean -fdq -- "${made[@]}"   # files that generate.py made here and the shared branch may have by now
	if ! git merge -q --no-edit FETCH_HEAD; then
		if [ -n "$(git diff --name-only --diff-filter=U -- . "${made[@]/#/:!}")" ]; then
			git diff --name-only --diff-filter=U -- . "${made[@]/#/:!}"
			git checkout -q FETCH_HEAD -- "${made[@]}"
			echo "solve these, then: git commit"
			exit 1
		fi
		git checkout -q FETCH_HEAD -- "${made[@]}"
		git commit -q --no-edit
	fi
	if [ -n "$GENERATED" ]; then   # those of this branch win, also over files that an older compiler made on the shared branch
		for d in "${made[@]}"; do ! git cat-file -e "$before:$d" 2>/dev/null || git checkout -q "$before" -- "$d"; done
		git diff --cached --quiet || git commit -qm "Generated files of this branch"
	elif ! git diff --quiet FETCH_HEAD HEAD -- "${made[@]}"; then
		git checkout -q FETCH_HEAD -- "${made[@]}"
		# A file for a new area is not there yet; checkout leaves it alone.
		git diff --name-only --diff-filter=A FETCH_HEAD HEAD -- "${made[@]}" | xargs -r git rm -qf --
		git commit -qm "Generated files as they are on the shared branch"
	fi
}

join
python3 tools/fledge/generate.py | tail -1 | cut -c1-300
# Modules that nothing calls yet are in no generated file.
git diff --name-only --diff-filter=d FETCH_HEAD HEAD -- 'engine/fledge/*.fdg' ':!engine/fledge/exports' ':!engine/fledge/game' | xargs -r -P "$jobs" -n1 bash -c '
	said=$("${FLEDGE:-fledge}" check "$1" 2>&1) || { echo "$1: ${said:0:600}"; exit 1; }' _ || { echo "modules: not pushed"; exit 1; }
{
	git diff --name-only --diff-filter=d FETCH_HEAD HEAD -- 'engine/fledge/*.cpp' 'engine/*/fledge/*.cpp' 'tests/fledge/*.cpp' ':!tests/fledge/compare' ':!tests/fledge/lab' | sort -u
	ls engine/fledge/generated/nemi_fdg*.c
} | xargs -r -P "$jobs" -n1 bash -c '
	case "$1" in *.c) gcc -std=gnu11 -fsyntax-only -w "$1" ;; *) g++ -std=c++20 -fsyntax-only -w -I. -Iengine -Ilibraries/include -isystem third_party -isystem third_party/box3d/include -isystem third_party/rmlui/Include -isystem third_party/stb "$1" ;; esac' _ ||
	{ echo "syntax: not pushed"; exit 1; }
if [ -n "$GENERATED" ]; then
	git add -A -- "${made[@]}"
	git diff --cached --quiet || git commit -qm "Generated files of the merged parts"
	echo "build this one, others push too fast for the tip: $(git rev-parse HEAD)"
else
	git checkout -q -- "${made[@]}"
	git clean -fq -- "${made[@]}"   # a file of a new area would stop the next merge
fi

# What others push in the meantime does not start the checks again: the build of the whole sees it.
for try in 1 2 3 4 5; do
	if git push -q origin "HEAD:refs/heads/$target" 2>/dev/null; then git log --oneline -1; exit 0; fi
	join
done
echo "not pushed"
exit 1
