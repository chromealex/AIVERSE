# Studio 5.0 acceptance

Follow-up to 9eb14e0b2b1568cac541156fe8abfdef6f1a7bff on the existing
project migration and plugin API branch. Roadmap is still in progress.
Use an isolated temporary project and profile, the current aiversemcp,
a native Studio host and the production frontend. Exercise migration
and plugin runtime through MCP, test legacy and opted-in activation and
capture the Studio window for devlog material. Windows CI is read only.

Expose the same migration review next to Open project in the Project panel.
After Later the user can rediscover the action from the project itself.
Route the request from a docked or detached Project panel through the
existing Studio UI broadcast to the main dialog for the same lifetime.

Project panel and acceptance script c4f56d50dc73ed3c8e12dc5a2f255daa2da21774,
plans c831ae71a40588b78dfbfd7b088f72a7bcdc19263 and b32b2c3fa4fb67739709063ba4f25e1ea96f03b5.
Updated apps/studio-web/src/App.tsx and panels/generated/ProjectPanel.tsx,
docs/api-versioning.md and tests/studio_plugins/project_compatibility.py.
Actual macOS desktop run with an isolated plugin profile and temporary
Harbor project passed through stdio MCP. The attached session exercised
legacy trusted, opted-in trusted and sandboxed operations. Studio rejected
a future minimum, deferred the upgrade and reopened the same review from
Project. External conflict blocked publication. A second review required
a new confirmation and reopened format 5 with no pending edits.
The initial harness sent a plugin reply during the project switch.
The corrected harness lets its control operation return first.
Two draft captures were discarded because the Project panel displayed
a path. It now shows the legacy format in the subtitle. Recaptured all
three states through view_screenshot, inspected the actual frames, ran
OCR and checked PNG chunks and bytes. Publication is deferred to main.
