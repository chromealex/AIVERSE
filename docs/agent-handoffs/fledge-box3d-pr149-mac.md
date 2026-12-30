# Box3D compiler candidate on ARM64 macOS

Nemi 2cd359e3fd, physics sources from 7e53934830 on
claude/project-thread-5t7520. Progress 31.3% switched, 57.8% written.

Fledge PRs 145 and 148 merged. The previous PR 149 head 2ea4be42
failed windows-x64-graphics in run 52582538897. tests/debug.sh --second
stopped at 900 seconds, exit 124. Main 92d50911 already carries the
1800-second Windows x64 allowance. Merged main into claude/box3d-package
as 2ce1c68ebf, pushed without force and checked that packages/box3d did
not change during the merge. GitHub now reports mergeable, CI pending.

Built the candidate with cargo build --release --locked. The package
entry packages/box3d/box3d.fdg passed 15/15 with each of JIT, interpreter
and release. Used a separate copy of the Nemi Fledge modules plus the
seven rigid files from 7e53934830. The initial local dependency paths
were refused because the projects are in different repositories.
Pinned all fourteen git dependencies to the candidate revision in that
copy, including box3d. Fetch and locked fetch succeeded. rigid_trial.fdg
passed 88/88 with JIT and again with --release including imported tests.

Keep the production compiler pin unchanged until PR 149 lands. Then
retest with the merged revision, run the scalar C++ comparison from
tests/fledge/compare/by_script, and verify speed before switching callers.
That comparison was not run here. The script currently uses GNU linker
options. Preserve old save compatibility constraints from the rigid
scenes handoff. No physics owner was removed.
