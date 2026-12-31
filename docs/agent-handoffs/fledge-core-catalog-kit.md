# Lua catalog admission for offline headless kits

Base fe967c94bf. Registration a94d047161, implementation 018218ff7c, tests 5e65cd5604.
Latest shared progress.py reading was 31.4% switched and 59.1% written.

Pass `--catalog-project "$PROJECT"` to both create and verify in
`tools/fledge/headless_kit.py`. A project with Fledge installers also needs
`--native-dir "$PROJECT/native"` on both calls. The existing project scanner
checks the native allowlist and bindings hashes the installers and staged AI files.
Community, alternate Pulse, and explicit rules bindings cannot be combined with
catalog validation. Static registrations stay on the existing kit path.

The same admission as compiler-backed AUTO checks every map against
`engine/fledge/tools/wizard_catalog.fdg` using the pinned interpreter and selected
numeric mode. As in Script.cpp, shared and map entries retain their first occurrence.
The manifest binds the checker source and records the existing wizard digest in
`catalog`. It covers simulation Lua bytes and ordered map assignments. Rechecking
after generation and on verify uses the shared scanner in check mode without
starting a compiler. Project relocation is allowed. As before, trust the producer
and pin the manifest separately when distributing a kit.

## Checks

- `python3 -B tests/tools/fledge_catalog_kit.py` passed 4/4 with the real builder
  and a compiler double. Tested stale bytes, extra scripts, swapped registrations,
  wrong mode, bad pins, missing options, wrong installers, changed checker, rejection
  by the checker, and source mutation during generation. The last case leaves a
  partial kit with no manifest, which requires a new output directory.
- `python3 -B tests/tools/fledge_headless_kit.py` passed the 8 selected Kit cases
  test_community_entry, test_map_rule_kit, test_bound_project, test_local_reuse,
  test_pin_line_endings, test_modified_inputs, test_metadata and test_linked_inputs.
- Real pinned compiler on macOS, one sample per mode, one Lua start callback
  setting state.x to 1. Calling identity with the compiler and then offline
  with the returned digest produced identical records. Deterministic took
  11.80 s and 221 ms, float took 11.54 s and 216 ms. Includes engine metadata.
  This measures admission only.

Next, run a complete kit build and compiler-free CMake selection in the integrated
tree. Those checks belong to the headless build change. No C++ or generated sources
changed here.
