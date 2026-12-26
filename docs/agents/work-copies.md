# Working copies for several agents

`tools/agents/workcopy.py` keeps the copies of parallel agents few and small. Recipe:
[aiverse-work-copies](../../skills/workflow/aiverse-work-copies/SKILL.md).

## What is shared and what is not

| Resource | How |
|---|---|
| Git objects | A copy is a `git worktree`; nothing is cloned |
| Archives in `docs/` | Left out of a lean copy (sparse checkout by exclusion, so new folders always appear) |
| Finished copies | `release` marks a copy free, `take` gives it to the next task with its build tree |
| Compiled objects | One ccache for all copies; `env` makes paths relative so that equal sources hit |
| npm downloads | One npm cache |
| Template packages | `~/.aiverse/packages`; parallel configures take turns (`tools/env/file_lock.py`) |
| Heavy builds, devices, ports | `slot NAME -- command` |
| Sources, build trees, CMake caches | Never shared |

Left out of a lean copy: `docs/evidence`, `docs/devlog/media`, `docs/handoff`, `docs/agent-handoffs/media`,
`docs/benchmarks` (`LEAN_EXCLUDES`). They stay in the index: commits, merges and diffs are complete. Git asks for
`open` before it adds a new file there. Tests that read recorded evidence (for example `perf_a05s_fps30`) need `open`
or `full`; gates and releases run on a full copy.

## Commands

| Command | Effect |
|---|---|
| `take BRANCH --base REF [--profile full] [--root DIR]` | Reuse a released copy or create one |
| `open PATH...`, `open --feature ID` | Bring left-out files into the copy |
| `full`, `slim` | Everything, or lean again; `slim` also registers a hand-made copy of yours |
| `release [--remove]` | Hand back or delete; refuses uncommitted, unpushed and unknown ignored files |
| `status [--json]` | State, owner, size and possible saving of every copy; no local paths |
| `env` | Exports for ccache and npm |
| `slot NAME [--count N] [--timeout S] -- CMD` | Run while holding a slot |

Put options before `--`. The owner comes from `--owner` or `AIVERSE_COPY_OWNER`.

Copies go to `$BUILD_ROOT/worktrees`, caches to `$BUILD_ROOT/shared`; `$BUILD_ROOT` defaults to `AIVERSE-builds` on the
build volume (`tools/env/build_volume.py`). On a Mac there is no fallback to the internal disk. On Linux without a
volume copies go to `.worktrees` and caches to the user cache folder. The build tree lives inside the copy, so the
external-drive rule holds and one deletion frees both.

The lease is a small file in the worktree's private Git folder. Claiming a free copy is one atomic rename, so two
agents cannot get the same one. The tool never prunes entries and never touches the main checkout.

## Measured (2026-12-24, Linux, 4 cores)

- Sources of a copy of 5.2.0: 1105 MB full, 383 MB lean.
- 66 objects of the net, audio, pack and text libraries: 72.5 s in the first copy, 4.7 s in the second (66 of 66 from
  the shared cache).

## Limits

- ccache must be installed and the generator must be Ninja or Makefiles. The Xcode and Visual Studio generators get no
  shared objects. On Windows use the preset `windows-msvc-ninja` ([settings](build-monitor.md)).
- Slots use a lock of the operating system: one machine only, and not across a mounted folder of a virtual machine.
- Cloud containers are separate machines. There only the lean profile saves space.
