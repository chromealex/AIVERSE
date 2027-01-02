# Battle project file requests

Implementation 3cb8040e68. Base 4ee1a2aef8 merged into the project
callback branch after c5db83c0d2. Last shared progress.py reading was
31.4% switched and 59.1% written. No Ready changes.

The pinned compiler rejected battle_bindings_test.fdg with FDG0012 at
cell_loads.fdg line 305. Its shared.rs captured_ptr recursively considers
functions of a captured type. The worker's collision piece reader and
the project adapter both accept a file name. The adapter in battle_cli
also captured a function of type fn(str,str) -> str!, the same type as
match_run.Owner.fold. State folds in match_setup and twin_hook capture
the game, which includes Gpu.door. This explains a pointer diagnostic at
a spawn site that never processes live match changes.

battle_cli now passes ProjectFile with project and name to the content
reader. The Fledge battle entry still resolves the real root and file,
checks containment and checks the file type. No changes to cell_loads,
hooks, thread safety rules, compiler, host ABI or command line. All
three importers now use the typed request.

## Checks

Ran Fledge 7e23e18aa9 with a temporary source tree on the designated
volume. Direct, unfiltered test invocations in fixed and float passed
395/395 each for battle_bindings_test.fdg and 394/394 each for
battle_cli_test.fdg. The report digest remained 14685981102725877805.
The standalone battle main.fdg passed check in both modes. No socket
was opened and no native build was needed.

The new test checks that each file belongs to the selected project and
that denying a script required by the map rejects host creation. Its
first assertion expected a raw reader diagnostic. Updated it to require
the existing normalized error from battle_project.embed_scripts.
Next include the two unfiltered tests in the integrated module run.
