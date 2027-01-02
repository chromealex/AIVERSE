# Headless AUTO for project callbacks

Plan `9c559bae8b`. Implementation and test `851f53da4f`. Tested against the
shared Fledge factory from `90da157e2e` with the further mixed-registration
guard from `007daa0615`. Last project measurement was 31.4% switched,
59.1% written. Integrate with that runtime and the
[project hook fixture](fledge-apps-project-hooks.md).

## Selection and validation

`apps/headless/fledge/Default.cmake` supplies the pinned compiler to the
existing catalog check for scripted projects. The Python helper keeps the
fast path for known registrations and validates their original hashes.
Only an unrecognized sequence needs the interpreter. This path is unavailable
to compiler-free kits. An already configured static registration cannot
upgrade itself to a newly discovered program during a build check.

`tools/fledge/headless_lab.py` passes the exact source texts and all distinct
ordered map sequences to `engine/fledge/tools/wizard_catalog.fdg` in a
single JSON payload. The helper calls headless_rules.factory and accounts
for base.hashes and Wizard dependencies. It does not instantiate the
resulting match or run any project Lua. New hooks use the same gate and
existing internal --wizard-* arguments. The digest now also identifies
each map and its ordered registration. Build checks compare the digest
without another interpreter launch. Source changes to the parser and
callback owners trigger reconfiguration.

## Checks

Registered `fledge_project_hooks_auto` in Program.cmake. Used a temporary
source layout with this branch's CMake and Python changes and the shared
engine checkout. Run the new test with a pinned release checkout and its
locked dependencies available.

```sh
python3 -B tests/tools/fledge_project_hooks_auto.py "$NEMI_FLEDGE_SOURCE"
python3 -B tests/tools/fledge_wizard_auto.py "$NEMI_FLEDGE_SOURCE" "$NEMI_TEMPLATES_DIR"
python3 -B tests/tools/fledge_headless_catalog_auto.py "$NEMI_FLEDGE_SOURCE" "$NEMI_TEMPLATES_DIR"
```

- Before the factory change the direct triggerlab script selected OFF.
  The final test passed in 74.35 s on macOS, covering deterministic and
  float selection, compiler-free rejection, same-timestamp replacement,
  a map swap preserving the set of sequences, unsupported syntax and
  extra sources. Separate maps can use a standard override and a direct
  call. A single map combining both requires native.
- An initial assertion expected a build-time failure message for a newly
  added file. CMake's glob detected the file and reconfigured to OFF before
  that target could run. The test now checks OFF for that case and uses
  timestamp-preserving edits for both build-time rejection cases.
- The existing Wizard test and copied catalog matrix passed. The Wizard
  build recheck took 0.50 s. The configuration fixtures used 4 MiB.
  No executable was rebuilt. The CLI comparison belongs to the project
  hook runtime stage.

Next run the registered test as part of the merged-tree CTest.
