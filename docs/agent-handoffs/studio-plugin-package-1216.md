# Packaged Studio plugin tools and desktop compatibility, 2026-12-16

The local branch `codex/verify-5-migrate-e42` incorporates combined 5.0
`d5ed6a5b8075d69fa92b3293488c02b662e2d01d` and main
`cec3f65ba501b99f70aa7642b6494677e40be8cb` in
`0aa01cdb92a447226ca729ba168732309d71d17f`.
Work stays within the in-progress `build/api-version-policy` and
`build/project-migrate-5` roadmap entries. The feature owners have
already recorded the Windows and Linux CTest results. The native module
ABI and E4.x gameplay changes remain with their current owners.

The Windows Studio target stages the web frontend and server but omits
the Python Plugin Manager modules and signed catalog configuration used
by standalone installations. The current isolated test copies the module
lists from source, which can hide a packaging omission.

Plan before implementation

1. Reuse the two CMake module lists in Windows staging. Keep those
   files in the release workflow's standalone copy.
2. Run the existing offline manager checks against actual staged files
   as well as an isolated source fixture. Validate failure on a missing
   staged dependency.
3. Exercise the existing project compatibility driver on Windows and
   Linux after the HTML5 host build. Check the real plugin activation,
   migration controls, conflict and explicit confirmation in temporary
   profiles. Require both successful process exit and linked-mode output.
4. Record local verification and leave platform execution open until
   the integrator has the workflow logs. No additional Studio build,
   external publication or removal of the ImGui editor in this stage.

Additional scope before the lookup fix

Linux already stages the same module lists but the plugin manager only
checks for a tool beside the executable on Windows and macOS. A standalone
Linux installation may lack both a source checkout and the engine assets
needed for source-root discovery. Use the existing host executable path
resolver there. Test the packaged MCP with an empty engine directory so
a developer checkout cannot satisfy this check.
