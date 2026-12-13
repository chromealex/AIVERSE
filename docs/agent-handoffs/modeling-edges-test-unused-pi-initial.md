# Modeling: drop the unused pi constant in the edges test

Base: main at 17e42d61e7. Branch `fix/modeling-edges-unused-pi`, code commit 57274b7b28.

## Problem

Commit 0773cc703f added `static const double pi = 3.14159265358979323846;` to `tests/modeling/edges.cpp` (line 29 before the fix). Nothing reads it. A full Linux clang build with `-Werror` fails on target `aiverse_modeling_edges_tests`:
- clang: `error: unused variable 'pi' [-Werror,-Wunused-const-variable]`;
- gcc does not warn.

A full-tree fork build found it (an earlier run on an older main: https://github.com/VirtualMaestro/AIVERSE/actions/runs/49076839824).

## Change

The line is removed. Test-only change; no engine behaviour change.

## Verification

- Before the fix: fork verify run on main 17e42d61e7, Linux clang, target `aiverse_modeling_edges_tests`: Build fails with `tests/modeling/edges.cpp:29:21: error: unused variable 'pi' [-Werror,-Wunused-const-variable]` (https://github.com/VirtualMaestro/AIVERSE/actions/runs/49121288003).
- After the fix: Linux gcc and clang build passes and `modeling_edges` passes on both (https://github.com/VirtualMaestro/AIVERSE/actions/runs/49121293462).
- No new test: the build itself is the test.

## Not run

- macOS and the Mac quick gate (asked of the project owner).

## Next step

Fill the verification result above, then mark the PR ready for review.
