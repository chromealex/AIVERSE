# Project VM argument and table cost

Plan cc6fd49cc9, implementation 97695f2d89 after 4cca934cc1. The hook
retains immutable decimal digits, never tables or fixed userdata. Scalar
argument lists with at least three entries have a fixed size. The last
call, query, rest argument and zero-result game.give still use the
variable-length path. Keep the budget charge and profiler position for
every literal. When saving a dense row, the first identity reservation
yields an empty record, so there is no need to visit it. Test aliasing
after a multi-result argument and a second invocation in project_grid.

Before this change 24 pairs on project_grid still missed the step target
(2.83 vs 2.85 us fixed and 2.82 vs 2.87 us float, native then Fledge).
The final 24-pair run reached parity in both modes. See the grid handoff.
Initial FDG0032 rejected implicit sharing of a struct array initializer.
Use an explicit map to initialize argument slots with immutable zero.

## Combined checks

Stage engine/fledge using tools.fledge.build_battle.stage_sources and the
lockfile and manifest. Stage tests/fledge/modules helpers and include these
test modules in cases.fdg in order:

    use project_arity_test
    use project_budget_test
    use project_grid_test
    use project_limits_test
    use project_spatial_test
    use project_tables_test
    use twin_base_test
    use twin_command_tables_test
    use twin_sandbox_test

Run fledge fetch --locked then fledge test cases.fdg with and without
--feature float, in JIT and again with --interpret. JIT first gave 405/406
while the interpreter passed. After c70440accc all four passed 406/406.
The compiled script comparison passed in both modes, including all 18
speed cases. An earlier CTest overlapped compiler input edits and selected
OFF in fledge_wizard_auto. With the final inputs stable all 32 tests passed,
108/108 checksums matched the original C++ rows and Income took 17 to 8 ms.
Shared actor and voxel save comparisons and six float hook cases passed.
Next isolate the JIT nested append issue in a compiler-only reproducer.
