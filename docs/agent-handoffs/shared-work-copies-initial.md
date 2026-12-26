# shared-work-copies — handoff

Owner: agents. Branch `claude/project-thread-7xdcid` from `origin/5.2.0`, code commit 218c04525dd67715efc59be110b0d59b079ad3b6.

What changed: `tools/agents/workcopy.py` (lean worktrees, reuse of released copies, shared ccache and npm cache, slots),
`tools/env/file_lock.py`, skill `aiverse-work-copies`, `docs/agents/work-copies.md`, links from AGENTS.md and two contracts.
`tools/skills/audit.py` accepts a path that Git tracks but a lean copy does not show.

Fixed on the way: two copies configured at once shared one `.part` file of the template downloads and one configure lost
its templates (seen in a real parallel configure). Temporary names are now per process and `fetch_templates.py` takes a lock.

Executed on Linux, 4 cores:
- `tests/tools/workcopy_test.py` 10 of 10, `tools/pkg/test_aiverse_pkg.py`, skill catalog, routing, audit, contracts, site check: PASS.
- Lean copy of 5.2.0: 383 MB instead of 1105 MB. CMake configures in it.
- 66 objects (net, audio, pack, text): 72.5 s in copy one, 4.7 s in copy two, 66 of 66 from the shared cache.
- Python CTests in a lean copy: 67 of 74 passed. Five need `aiverse_headless`/`aiverse_graphcheck`, which were not built.
  `perf_a05s_fps30` reads recorded evidence and needs `open` or `full`. `skill_audit` failed and passes after the fix above.
- Three parallel `fetch_templates.py` into an empty cache: all succeed, each package downloaded once.

NOT RUN: Mac (Mac quick, ccache on the build volume), Windows (msvcrt lock), full C++ suite (no C++ change).
`tools/readme/check.py` reports eight translations without `docs/distributed-world.md`: inherited from 5.2.0.
The README skill count was behind the catalog and is now 354.

Next: on the Mac run `workcopy.py status`, install ccache if it is missing, and let every owner slim their own copies.
