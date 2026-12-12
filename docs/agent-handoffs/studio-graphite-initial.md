# Studio Graphite
Owner Studio, feature/studio_graphite from 06ba516f98.
Implement the approved compact workspace via Studio UI, nested dock, panel input, project maps and native asset catalog.
Scope in docs/features/studio-graphite.json. Preserve floating layouts, inspector pins, drag, real surfaces and project boundaries.
Accept with native input, browser selection, dock persistence and graph checks. Baseline typecheck blocked by missing jsonc-parser, restored in the isolated external dependency tree.

## 2026-12-13 · Shared workspace stage

`feature/studio_graphite` implementation `86c8634357137fa63a3b99d11767df587bff15eb`.
The [stage record](../handoff/studio-html5/graphite-workspace.md) lists changed paths, API compatibility,
commands, evidence and next checks. Production web build, 461 web tests and the native InputFlow target passed.
Three pre-existing Python failures persist. Next verify native webview focus, project metadata and renderer sizing.
No main merge or CI publication.

## 2026-12-13 · Inspector fields

Follow-up on aa5d774426. Make transform values readable in a narrow Inspector, align scalar editors,
preserve existing input and validation and remove legacy blue from Graphite scene placeholders.
Check the actual Studio web build with Playwright, including numeric edits and resizing.
Include hierarchy grouping in the search toolbar and preserve project modes and preview refresh.

Implemented on `feature/studio_graphite` in `4accec832998045debd1cd727086e396f282d3a2`.
See the [Inspector and Hierarchy stage](../handoff/studio-html5/graphite-workspace.md) for affected paths,
browser measurements and remaining host checks. 461 web tests passed. Three prior Python failures remain.

## 2026-12-13 · Browser Inspector model

Follow-up on 5041040fa3. Separate demo entity enablement from Transform, show position, rotation
and scale and remove the duplicate preview note. Cover inspector state across selection and undo.

Implemented on `feature/studio_graphite` in `41fee9b4f19852310229bc994969f4733ffe57e8`.
See the [Studio stage record](../handoff/studio-html5/graphite-workspace.md) for all affected files and checks.
463 web tests passed. Three prior Python failures remain. Native acceptance pending.

## 2026-12-13 · Native workspace verification

Follow-up on dc7b4c200c. Exercise the portable macOS host with a copy of the bundled triplanar example,
including asset selection and the inspector. Preserve native component notes on the entire header without an icon. Native scene picks in the normal Metal sibling bypass browser
clicks. Use the existing native selection notification for temporary shelf dismissal. Reconcile the three
outdated Studio verification checks with current project asset resolution, InputFlow and capture lifecycle.
