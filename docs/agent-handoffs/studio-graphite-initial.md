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

## 2026-12-13 · Metal selection and Inspector notes

Branch `feature/studio_graphite` at `8526df3185cb84d69f8b41d294f446a059e1888a`.

* PASS portable Release `aiverse_studio` on macOS, 9 matching web files, 131 app files checked for private paths.
  The first non-portable build was interrupted to enable path stripping. Generic prefix literals in the executable
  terminate immediately and contain no local path.
* PASS `npm run build` (large bundle warning), `npm run test:web` (463), Studio Python discovery (76),
  structural feature check and diff check.
* Native UI on a disposable Triplanar stone copy with duplicate textures under Textures/Stone. Selected sculpt
  shows Position 10/0/10, Rotation 0/0/0 and Scale 1/1/1. The Mesh Renderer header exposes its rule note
  and read-only mesh. Type grouping and restore worked. Shift and Command combined three folders into
  three distinct files. A Metal pick returned from texture settings to the same sculpt and closed the temporary
  drawer. Pin retained the drawer. Lock retained texture details through another pick.
* FAIL Ctrl-click did not change selection on macOS and thumbnails painted over captions in WebKit.
  CTest passed 8/9. studio_session expects four example widgets but StudioLuaPanel now creates a fifth
  preview3d widget. Next correct the example assertion, handle Mac context clicks once and contain thumbnails.
  Hosted CI, other desktop hosts and merged-tree quick gate pending.

See the [stage record](../handoff/studio-html5/graphite-workspace.md) for all changed paths.

## 2026-12-13 · Native follow-up plan

Check WebKit folder activation and thumbnail size, test persisted pin and verify all five Lua example widgets.

## 2026-12-13 · Folder selection and thumbnail follow-up

Branch `feature/studio_graphite` at `c4c2038d37814accf87657355320b355a2606872`.

* PASS native Graphite Preview on macOS, 1440 × 900. On restart the Assets pin stayed on.
  Ctrl-click added and removed the nested Stone folder without duplicates. Selecting materials and
  Textures returned three files. Ctrl-click in WebKit now forwards the modified context event once
  through the native list selection owner. The first CSS containment pass prevented overlap but left
  small previews. The final pass fits square textures to the available height above both captions.
  With sculpt selected, all five Inspector views fit on a single row in the default right dock.
* PASS Release Studio with the latest web bundle, 9 dist files compared and 131 app files checked.
  The application ran with a dedicated test identity on a local copy of demos/model-triplanar.
  PASS npm build and 463 web tests. Vite still reports a large chunk. PASS 76 Studio Python checks
  against that bundle and 9 focused CTests including studio_session. The Lua example test checks all
  five widgets, including the independent 3D preview, and still checks both gizmos.
* Reproducible command and results in `docs/evidence/studio-graphite-1213.json` and
  `docs/evidence/studio-graphite-1213.log.txt`. Structural feature check passed.
* NOT RUN hosted CI, Windows, Linux, large project timing and merged-tree Mac quick gate.
  Next verify those environments and record release captures before main integration.

See the [stage record](../handoff/studio-html5/graphite-workspace.md) for all changed paths.

## 2026-12-13 · Panel placement and shared fields

Reproduced Project dropped onto Inspector becoming a full-width top strip. Offer a one-click status bar undo while the new layout is current. Use the existing dock
tree to calculate the result before release. Cover tab ordering, shared target geometry, cancellation,
and compact rows across all component descriptors including collider dimensions and bounds.

The preview exited with signal 11 when a timer reached surfaceDrawable after main window closure. Keep the shell window alive through shutdown and invalidate timers before closing owned windows.

## 2026-12-13 · Tab placement and shared property rows

Branch `feature/studio_graphite` at `697b8f3e305ecb71e3cf6293617b4b96997cb85c`.

* Reproduced Project dropped on Inspector opening a full-width top row. The former perimeter zone covered the tab strip. Hit-test tab insertion by midpoint, use the body for stacking or local splits, and reserve four explicit handles for workspace splits. Compute the preview from the resulting dock tree after empty stacks disappear. Guard invalid splits and support one-step layout undo only while the result is current. No scene history or layout format changes.
* Route desktop tab drags via the existing panel InputFlow host. Preserve button state in WebKit, flush the last motion before release and discard stale replies on capture loss. The browser preview uses the same placement rules with native HTML drag and drop.
* Standard Inspector components share propertyRows and PropertyVector. Numeric axes group by consistent labels, keys or explicit descriptors. Cover 2–4 axes, units, limits, mixed values, locks, ambiguous labels, independent numeric fields and menu fields. Custom editors retain their own layouts.
* PASS macOS Release Studio build, web production build and staged assets. The prior close crash (signal 11 in the gamepad timer) no longer reproduced after retaining the main window and invalidating both timers on close. Exit 0, relaunched successfully.
* PASS native macOS WebKit and Metal preview at 1440 × 900 on a disposable Triplanar stone sample. Project inserted before Inspector, empty strip insertion and both reorder directions worked. Split below Inspector and merged back via the center. Verified single-click undo after tab insertion, local split and full-height right split. Confirmed Hierarchy and the previous layout returned. Selected sculpt and checked Position (10, 0, 10), Rotation (0, 0, 0) and Scale (1, 1, 1). Additional component descriptors and cancellation covered by automated tests.
* PASS clean commit report docs/evidence/studio-graphite-dock-1213.json with 473 web, 76 Python and 9 focused native tests. Existing chunk-size and WKProcessPool deprecation warnings remain.
* NOT RUN hosted CI, Windows, Linux, large project timing and merged-tree Mac quick gate. Next check those targets, verify drag feedback and capture release frames before integration.

See the [stage record](../handoff/studio-html5/graphite-workspace.md) for all changed paths.

## 2026-12-13 · Divider capture, reference fields and object space

Keep dock and folder splitters captured across rapid movement and commit the final location. Replace inherited read-only mesh and material values with validated per-object overrides through the existing Studio property owner. Retain the selected frame for loaded models before skipping proxy drawing. Check undo, invalid assignment, independent type defaults and local versus world movement.
