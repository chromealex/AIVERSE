# Standalone package roots for number_prefix

Registration 17e02ee151. Implementation a7325c5e8c after b5d212a799.
The first land.sh stopped in nemi_editor_fdg before publication because
game_rows now imports number_prefix. The compiler resolves names from
the main program directory. Followed the existing links to game_rows in
apps/editor/fledge and tools/nemibuild/fledge and to model_draft in
tools/programs/fledge. Each new relative link resolves to the same module
as the engine uses, verified by cmp. No C++ behavior changed. See
fledge-core-json-prefix.md for the native number comparisons.

After correcting a shell loop variable that shadowed the executable
search path, fledge check passed from all three package directories on
nemi_editor_fdg.fdg, nemi_build_fdg.fdg and nemi_tools_fdg.fdg. Editor
and tools emitted f32 precision warnings. Rerun generated integration
via land.sh. Progress 31.4% switched, 59.3% written.
