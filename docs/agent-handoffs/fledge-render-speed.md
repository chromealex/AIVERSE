# fledge-render — speed of the parts that are done

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-strata-files.md.
The owner's rule of 2026-12-28: everything in Fledge that is slower than the C++ before gets faster, small calls and landed parts too.

- Scans (`splat_*.fdg`): numbers of a file are read 4 or 8 bytes at a time, turned places and harmonics as lists, the ground by a table of heights,
  light point after point. Pictures, relief and light inside (`texture_*.fdg`, `macro_*.fdg`, `subsurface.fdg`): loops without index checks.
- Animation: motions by rule are written where they belong; of a clip without packed memory only the keys around the time are copied
  (`nemi_fdg_pose_needed`); a time inside of a clip needs no division.
- `engine/data/Json.cpp`: text without spaces, which settings go through on their way to the library, is written in one pass, twice as fast.
- `engine/fledge/fledge.toml` pins the package `noise` to the commit of PR 92 of chromealex/fledge: goes to its `main` when that is merged.

What was learned, for other parts:
- Several large arrays of the same size can start at the same place of the pages. The processor then keeps only 8 of them in its first cache:
  loops over more lists ran up to three times slower. PR 92 of Fledge gives each large array another start.
- Index checks go away only for indices written directly in the loop (`a[i*3+1]`, not through a `let`), and only in loops whose body is not
  large: `src/fast.rs` of Fledge leaves loops alone above a limit. With 400 instead of 150 the ground, the light and the records of scans
  are 1.3 to 1.6 times as fast, for 1.5 % more code.

Still slower than the C++, and what helps: settings that go through text (1.3 to 1.4 times, once for an object) until the callers are in Fledge;
clips that nobody packed; single small calls, for which PRs 83, 86 and 87 of Fledge are open.

Numbers: docs/fledge/render.md.

Checked in a Linux container (x64, GCC): 100 programs `nemi_fledge_*_tests` with the digests of the C++ before.
NOT RUN: frames, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: residency of STRATA pages.
