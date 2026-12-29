# Studio plugin report lost while a project opens: port to main

Windows MSVC of CI run 52385257374 (main `9d65ca02`) failed after CTest in `tests/studio_plugins/project_compatibility.py`:
"Timed out waiting for linked Studio activation". The page reports the states of its plugins once. A host that is still opening the
startup project refused the report, and the page never sent it again.

This is commit `5db7e8ba73` of branch `6.0.0` under main's names, unchanged otherwise: the host takes the report at any time, and the page
sends a refused report again (500 ms, doubled up to 8 s).

Checked on Linux: web typecheck, `npm run test:dock` 123 of 123, both changed native files compile with GCC (syntax only).
NOT RUN: the Windows check itself (only CI of main builds the native Studio there), Mac.

The same run has Plugins (Android SDKs) red because RuStore's Maven server serves no files. That is outside this repository.
