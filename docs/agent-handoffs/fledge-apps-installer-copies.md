# Standalone project copies with built-in installers

Base 42eae74a7d, implementation 053d28bd1d. Last shared progress.py
measurement was 31.4% switched and 59.3% written.

## Scope

Compared examples/native/libraries and examples/native/strategy against
their CMake declarations, project_native.fdg and the generic Fledge
registration in engine/fledge/project_native.fdg. Library v8 and strategy
v4 use the same install functions as generic headless. Recomputed the
existing complete pins from sorted names and LF-normalized input hashes,
covering 16 and 7 files respectively, including settings and probes.

Default.cmake now recognizes those two exact directory copies under a
project's native directory. The factory guard checks the entire pin again
at build time. headless_data.py requires one corresponding registration in
the rule fragments, rejects an AI companion and rechecks the physical
installer. Program.cmake keeps that installer out of the builder arguments,
so project source never replaces the generic registration. Copied projects
can only use the generic installer path during kit selection. No change
to explicit OFF, ordinary Fledge-only projects or native C++ registration.

## Verification

Ran python3 -B tests/tools/fledge_headless_installer_copies.py with the
pinned source checkout on the designated build volume. The original
selector chose OFF for the first unmodified copy. The final test passed
for both renamed projects, both numeric modes and both automatic and
explicit project native directories in one reused build. Checked generic
binding.key, factory and data targets, same-timestamp changes to the
installer, CMake declaration, C++ implementation, settings or header and
included rule fragment. Also checked OFF, hot reload, extra AI, missing
installer and a symlink. The fixture warned about unused hot reload
options on OFF configurations. JSON validation and diff checks passed.

No executable or kit was built in this stage. tests/tools/fledge_headless_copies.py
calls the new test. Run the combined selector suite after integration and
record separate C++ runtime comparisons for the two projects.
