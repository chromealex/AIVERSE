---
name: aiverse-work-copies
description: Keep working copies few and small when several agents work on the project - decide whether a copy is needed, take a lean or released one, share the compiler cache and downloads, queue for exclusive resources, hand the copy back.
---

# Working copies for several agents

Use before creating a worktree or clone, before spawning agents that will read or edit the engine, when the disk
fills up, or when two agents compete for a build, a phone or a port. One tool does it: `tools/agents/workcopy.py`.
Set `AIVERSE_COPY_OWNER=<task or thread name>` once. Reference and measurements: `docs/agents/work-copies.md`.

## 1. Do you need a copy at all?

| Work | Copy |
|---|---|
| Read, search, review, plan | None: `git show origin/<branch>:<path>`, `git grep <words> origin/<branch>`, `git diff A...B` |
| Several agents on one task | One copy for the task. One agent edits at a time; the others read it or return a patch |
| An independent task with its own branch | One copy, taken as below |
| A new stage of the same task | The copy you already have |

Never `git clone` next to an existing repository: worktrees share all Git objects, a clone duplicates them.

## 2. Take

```sh
python3 tools/agents/workcopy.py take feature/aiv123_name --base origin/5.2.0
eval "$(python3 tools/agents/workcopy.py env)"        # in the copy, in every new shell that builds
cmake -G Ninja -S . -B build/release -DCMAKE_BUILD_TYPE=Release
```

`take` first reuses a copy that somebody released (its build tree stays warm) and only then creates one. It refuses
a branch that is already checked out: continue in that copy or agree with its owner. A lean copy leaves out archives
nobody compiles (evidence, devlog media, old handoff captures, benchmark reports).

- Keep the build tree at `<copy>/build/<configuration>`: at the same relative place equal sources hit the shared
  compiler cache from every copy. Use Ninja or Makefiles; Xcode does not go through ccache.
- Never share a build tree, a CMake cache or a source folder between two agents. Share caches only.

## 3. When a left-out file is needed

- Your feature's evidence: `workcopy.py open --feature <manifest id>`. New evidence, before recording it:
  `workcopy.py open 'docs/evidence/<report id>*'`. Any other path: `workcopy.py open docs/benchmarks`.
- To only read one file: `git show HEAD:<path>`.
- Strict audit, the full test suite, site build and release need everything: `workcopy.py full`, then `slim`.
- A "missing file" under `docs/` in a lean copy is not a deletion. Never "restore" or commit around it.

## 4. Exclusive resources

```sh
python3 tools/agents/workcopy.py slot full-build -- cmake --build build/release
python3 tools/agents/workcopy.py slot android-phone -- <device test command>
```

`slot` waits for its turn, runs the command and returns its exit code; the slot frees itself even after a crash. Use
`full-build` for whole-tree builds, not for one target. Common names: `full-build`, `android-phone`, `iphone`,
`studio-mcp`. Slots work between processes of one machine, not between a Mac and a cloud container.

## 5. Hand back

Commit, push, write the handoff, then `workcopy.py release`. When no more work is expected, `release --remove`
deletes the copy and its build; the branch stays. The tool refuses uncommitted, unpushed or unknown files: look at
them, do not force.

- Only your own copies. Never slim, release, remove or `git worktree prune` another agent's copy. An entry that is
  not visible here may be alive in another session.
- `workcopy.py status` shows every copy, its owner and what slimming would save. An old copy of yours made by hand
  joins with `workcopy.py slim`. For copies without an owner give the user the list; they decide.

Code: `tools/agents/workcopy.py`. Test: `tests/tools/workcopy_test.py`. No library target.
