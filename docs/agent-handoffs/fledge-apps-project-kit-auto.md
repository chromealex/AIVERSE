# Compiler-free project kit admission

Registration `f14788738d`, test `67c56ee636`, base `fe967c94bf`.
Use a trusted explicit kit created with `--catalog-project` and the same project.
The reference case is scripts/cells.lua from fledge_project_late_require.py
with its unchanged scripts/lib/grid.lua dependency.

Run `python3 -B tests/tools/fledge_project_kit_auto.py "$kit" "$project"`
with the designated build temporary directory outside both inputs.
This is an explicit CLI check. It makes private copies to exercise mutation
and relocation. It is not registered as a CTest on user projects.

The test clears compiler variables and configures fledge_headless_targets
with one cache. The existing fixture checks executable sources and native links.
The data and kit guards must both pass initially. A changed import or a
different registration in the actual map file must fail both guards before
reconfiguration. A different catalog digest and invalid manifest JSON must
each fail kit verification. The test restores each file's original timestamp,
checks selection OFF with the changed bytes, then checks ON and reruns the
affected guards after restoring the original bytes.

The CLI import and argument parser passed via `--help`. The catalog kit creator
and verification code are being integrated separately. The real kit run is
pending in the integration checkout.
