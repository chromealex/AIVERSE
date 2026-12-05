# Independent native Studio preview sessions

Status: implementation in feature/studio-preview-sessions; native/GPU, WebView and package-loader acceptance outstanding. This is a genre-independent editor presentation capability, not a gameplay ECS system, a live simulation, or a new rendering backend.

## Ownership and limits

The main Studio Scene remains untouched. A trusted host supplies a copied authored map or detached saved map, explicit orbit camera and native owner. The render-owner thread services up to two private offscreen StudioScene contexts; up to eight logical sessions. One outstanding ticket and one unread output per session. Camera and document changes invalidate old generations. GPU retirement is required before resources can be reused. No session data is persisted to the project. Current authored map tracks edits; explicit saved maps are pinned until reload.

| Limit | Value |
|---|---|
| Web/MCP image extent | 2..512 per axis, at most 147456 pixels |
| Interactive moving image | at most 256 per axis and 36864 pixels |
| Native renderer | at most 2048 per axis, 2097152 pixels |
| Submission policy | at least 80 ms between accepted Web/MCP submissions per session |
| MCP owner | two sessions per authenticated connection |
| Package grant | two sessions per package across dedicated views; up to 32 explicit map paths |
| Encoded PNG | at most 750 KiB before Base64 |

These are configured limits, not performance results. Pixel transport is native PNG snapshots. Exact RGBA8 SHA-256 identity can suppress duplicate encoding/transfer, not GPU rendering. The client coalesces camera changes and restores settled resolution after 220 ms. Hidden React panels close their session.

## Project-local Lua

Review the example at `examples/studio-preview/extensions.lua`; merge its widgets and callbacks into the project's existing editor/extensions.lua, then open the Extensions panel. Do not overwrite an existing extension. A preview3d widget has id, label, optional map (project-relative maps/...json), camera and optional cameraRevision. A changed cameraRevision applies a new camera declaration. Ordinary widget refresh must not reset navigation. on_preview_pick(ctx,id,hit) receives native hit identity, map, revision, ticket and generation; return a local status string or nil. No editor command is dispatched from this callback. The example has two separate viewports and a reset button.

## Trusted React panel

Use the existing component, not a second renderer:

```tsx
import { useRef } from 'react';
import NativePreviewViewport, { type NativePreviewController } from '../components/NativePreviewViewport';

export function MapReview({project}: {project: string}) {
  const overview = useRef<NativePreviewController>(null);
  return <>
    <button onClick={() => overview.current?.setCamera({yaw: 90})}>Side view</button>
    <NativePreviewViewport project={project} title="Overview"
      initialCamera={{x:4,y:1,z:4,distance:12,yaw:35,pitch:35,ortho:false}}
      controllerRef={overview} />
    <NativePreviewViewport project={project} title="Detail"
      initialCamera={{x:4,y:1,z:4,distance:4,yaw:145,pitch:30,ortho:false}} />
  </>;
}
```

Actual frame pixels are shown inside the owning panel. Click selects locally; native InputFlow maps left drag to orbit (perspective) or pan (orthographic), middle/Shift drag to pan, right drag to look, wheel to zoom, WASD/QE to translate, Shift to accelerate and F to focus selected bounds. Focus uses conservative rigid geometry bounds. Inspector is read-only. CPU picking approximates rigid geometry, not an exact rendered ID buffer; deformation, material alpha and LOD parity are not certified.

## Native bridge / MCP contract

WebView uses studio.previewSession.<action>; the authenticated aiversemcp tool is studio_preview_session with action and exact expectedProject on every call. Session/ticket/generation identifiers are decimal strings, never JS numbers. All native calls run against the owner selected by the host; no caller-supplied owner.

| Action | Required input in addition to session (except open/closeAll) | Output |
|---|---|---|
| open | camera, optional map; WebView optionally extensionWidget | session |
| update | camera (programmatic setter) | empty result |
| input (WebView only) | samples (0..64 physical snapshots), optional per-sample pick candidate | camera, changed, focus, optional pick/pickDenied |
| reload | none | empty result |
| submit | width, height | accepted, optional ticket |
| poll | optional displayedTicket and knownImage | ready, pending, current, and frame data when ready |
| pick | ticket, generation, u/v in [0,1) top-left | available, hit, object metadata |
| close | none | empty result |
| closeAll (MCP only) | no session | empty result |

Camera has x/y/z (world metres), distance, yaw/pitch in degrees and ortho boolean. Submit accepted:false is backpressure, not a frame. Poll does not block until a future frame. Pending can include invalidated tickets awaiting safe retirement. If a ticket retires without output, resubmit. Error replies must not be interpreted as image success. Successful frame includes imageKey, dimensions, selection, ticket, generation; WebView receives PNG data URL, MCP receives PNG image content plus text metadata. With knownImage equal to the returned key, notModified=true omits the image; retain previous exact pixels and adopt new ticket/generation. current indicates the queried delivered ticket is still resident and current. Picking unavailable differs from available with no hit. Never pick an old camera or generation.

Sample MCP open arguments (substitute real project path and frame target):
```json
{"action":"open","expectedProject":"/path/to/open/project","camera":{"x":4,"y":1,"z":4,"distance":12,"yaw":35,"pitch":35,"ortho":false}}
```

The example capture client uses real MCP stdio, tools/list and tools/call, keeps the authenticated connection alive for both sessions, writes only user-specified output files, and closes all sessions on completion. Studio must already be running with the target project and native backend. The headless fallback refuses this tool.

```bash
python3 examples/studio-preview/capture.py --mcp "$MCP" --engine "$ENGINE" \
  --port 47321 --project "$PROJECT" --output "$CAPTURES"
```

## External installed SDKs: integration boundary

The native-only StudioPreviewPackageScopes policy has explicit package/project/saved-map grants, optional picking, bounded sessions and fail-closed revocation. A dedicated WebView must be reserved before any script runs, granted only by the verified package loader, and retired on navigation/disconnect/project close. Never forward main-shell broadcasts or arbitrary Studio RPC to a restricted view. Native plugin modules and JS sharing the trusted shell are not isolated by this policy. The preview host can now open an installed package that declares the additive preview contract below. The older Medical native loader and package manager live on a separate host branch and are not yet integrated with this branch. No package sandbox or Hospital SDK compatibility claim is made; do not update its engine.lock before integration and acceptance.

## Installed package preview admission

The Extensions panel includes Installed SDK preview. Enter an installed package ID, one or more exact saved map paths (one per line), and optionally allow picking. Native approval is required for every open; review package/version, project, maps, HTML digest and capability. The loader reads the existing per-user StudioPlugins directory (AIVERSE_STUDIO_PLUGIN_HOME override), never a project-relative executable or URL. It expects an additive declaration in the existing installed plugin.json:

```json
{
  "id": "example-sdk",
  "version": "1.0.0",
  "preview": {
    "abi": "aiverse-studio-preview-1",
    "entry": "preview.html",
    "picking": false
  },
  "files": {
    "preview.html": "<sha256 of exact preview.html bytes>"
  }
}
```

This is the preview admission subset, not a complete manager/release manifest. The entry is a self-contained HTML body fragment (inline CSS/JS and data images); native wrapper supplies the document/CSP and the advisory grant. Existing native SDK ABI and other file hashes remain the manager's responsibility. The current published Medical/Hospital packages do not provide this entry. No new installer, package downloads, native code loading or publisher-signature claim. A package update must be approved anew; already open windows use the captured bytes and native grant until closed/project retirement.

## Dedicated macOS, Linux and Windows package windows (partial)

Native host API now has openPreviewPackageWindow(grant,verifiedBody). The macOS shell creates an independent WKWebView and Linux uses a dedicated ephemeral WebKitGTK context. Both register the grant before loading the shared in-memory document and route only direct preview replies. It is not exposed as a shell or MCP command. The installed preview reader and native confirmation provide the approved grant and verified HTML bytes before invoking this API. Windows uses a separate WebView2 environment and profile directory, a synthetic HTTPS document intercepted in memory, direct per-view replies and no shell folder mapping. Profile files may remain until browser exit or later cleanup; it is not an ephemeral profile. Initialization checks project lifetime before granting access. All three native adapters require runtime acceptance.

For a real manual macOS/Linux/Windows smoke check, set AIVERSE_STUDIO_PREVIEW_PACKAGE_FIXTURE_MAP to an existing project-relative saved map before launching Studio. The built-in fixture will mount one dedicated window when the project loads, request an actual PNG and expose a shell-denial button. Close it and verify GPU retirement. No external package bytes are loaded by the fixture. The native fixture has not been run.

## QA gate

From a configured native Studio build tree:
```sh
cmake --build "$BUILD" --target aiverse_studio_verification --parallel 4
ctest --test-dir "$BUILD" -R '^studio_preview_|^studio_render_thread$' --output-on-failure
python3 tools/mcp/audit_registry.py "$MCP" --engine "$ENGINE" \
  --feature-manifest docs/features/studio-preview-sessions.json
python3 tools/skills/catalog.py generate
python3 tools/skills/catalog.py check
python3 tests/skills/catalog_test.py
python3 tools/skills/audit.py --strict --skills aiverse-editor-extension
```

Also build and test apps/studio-web. Native GPU fixture is registered for macOS Metal and Linux Vulkan Studio builds; actual GPU test execution, Windows GPU acceptance, dedicated SDK view integration, authored forest pixel parity, UI interaction, disconnect tests and performance measurements still outstanding. Inspect actual captures and prove two simultaneous cameras, stale pixels rejection, camera/selection isolation, close-in-flight and project retirement. Do not treat successful catalog/registry validation as native/GPU acceptance.

## Preview InputFlow

C++ per-session InputFlow resolves navigation. DOM adapters submit physical snapshots (`cancel`, `buttons` DOM mask 0..7, `keys` DOM codes KeyA..KeyZ and ShiftLeft/Right, `dx`, `dy`, `wheel` CSS pixels, `height` CSS pixels, `seconds` 0..0.1). Cancellation needs only `cancel:true`. Other samples require every field. Call input after previous frame retirement and before next submission. Programmatic update remains supported. Picking uses the existing native frame-scoped implementation; physical selection is now resolved by InputFlow. Profile UI remains pending. No MCP device injection, no authored changes.

Both the shared React viewport and Hospital SDK development panel now use the native endpoint for navigation; no fallback to browser camera motion. Keyboard Focus uses a one-shot Triggered event, not the sticky held state. Explicit camera updates preserve physical input state until the next sample/cancellation. The package dependency pin is deliberately unchanged pending combined acceptance.

### Physical selection (Stage 3r)

InputFlow Select release is resolved by the per-session controller. PointerMotion measures cumulative slop (4 CSS px); drags, Shift/middle/right chords, cancellation and navigation/focus in the same batch suppress picking. A DOM release may attach a `pick` candidate `{ticket,generation,u,v}` describing the exact displayed frame, not a selection command. Only the native Select action invokes the existing owner/frame scoped pick; installed packages still require the native picking grant. The direct pick RPC remains available for explicit programmatic inspection. Both React and Hospital consumers now forward these samples; native tests pending.

Hospital SDK selection implementation:  https://github.com/chromealex/AIVERSE-SDK-Hospital/commit/cc7256099cbdcfaefc09641b672f1ab71d3edf50 (development only; not an engine compatibility pin).

## Local preview keyboard profile (Stage 3u)

Studio Input panel → Studio preview navigation uses the trusted shell methods `studio.previewInput.get/set`. Seven letter-key bindings (forward/back/left/right/up/down/focus) have explicit stable mapping IDs 101–107, and all existing mouse mappings also have fixed IDs. Storage is the existing InputFlow version-1 profile format in the per-user settings directory, separate from gameplay profiles. Canonical load/save/applyProfile are reused; duplicate keys, unknown IDs, unsupported devices and malformed profiles cannot partially change mappings. Invalid stored data falls back to defaults with a warning and may be repaired by saving. Settings RPC is not exposed to restricted package views. New/reopened sessions load the same profile; existing sessions retain their mapping until reopened to avoid reinterpreting queued input. Mouse, touch, gamepad and main Scene profile integration remain future work. No project data changes.

WebView open replies include the effective session `bindings` (IDs, action labels, letter keys). Consumers display this snapshot rather than reading or editing the user's settings. The snapshot is specific to the session, including after a profile change in another window. No settings capability is granted to SDKs.

## Touch and gamepad physical samples (Stage 3w)

Optional `touch:{phase,id,x,y}` carries local CSS pixel contacts through the existing platform InputFlowAdapter. One finger maps to orbit (perspective) or pan (ortho), two contacts to centroid pan and pinch zoom; a single-finger release without drag can select on the existing exact frame. No SDK-side recognition. Extra contacts are ignored; cancellation resets touch state. Optional `pad:{connected,axes:[4],buttons:[17]}` uses the standard Web Gamepad physical layout (axes -1..1, buttons 0..1). Native InputFlow maps left stick to fly, right stick to free look, bumpers to vertical move, LT/RT to zoom and Y to focus, with deadzones and a neutral acquisition guard. Disconnect cancels only pad controls. Input is local to the session; no additional native backend polling. WebView support is conditional on the standard Gamepad API; native OS backends are not yet wired to these image previews. Touch and pad default bindings are fixed in this stage. Native and WebView acceptance pending.

The shared React viewport forwards at most two physical touch contacts and polls the first connected standard-layout browser gamepad only while its viewport owns document focus. A pad switch sends a disconnect sample before acquisition. Touch pointer capture loss cancels the gesture. Browser Gamepad API availability is not guaranteed by native WebViews; no fallback to another input resolver.

Hospital's development consumer now forwards the same optional device samples: https://github.com/chromealex/AIVERSE-SDK-Hospital/commit/cbd679d9e1eced845ca03134c65df04f8aa4a997. Mixed mouse/touch gestures cannot select via the other device while a touch is held. Keyboard profile bindings remain configurable; touch/gamepad defaults remain fixed. Hardware availability, latency, and native GPU tests are not certified.

## Main Scene navigation (Stage 4a)

Native macOS/Windows Scene navigation now routes physical mouse/keyboard/wheel snapshots through StudioSceneNavigationInput (canonical InputFlow context). Existing StudioScene camera methods retain their original sensitivities and special globe behavior. Authored tool capture, selection and editing remain with StudioHost, unchanged. Native key steps retain OS repeat behavior; continuous HTML5 camera routing is a separate next stage. No gameplay or preview session mapping changes. Tests authored, not executed.

## HTML5 main Scene camera (Stage 4b)

The composite viewport sends physical button/modifier snapshots, mouse deltas, physical wheel units and held keyboard codes to `studio.viewportInput(kind=cameraPhysical)`. Native InputFlow chooses navigation, focus/reset and fly speed; existing native camera math and auto-iso toolbar commands are retained. The host resolves fly acceleration and wheel speed. DOM retains authored tool capture, road/area/pick and gizmo routing; these are not yet fully migrated. Programmatic camera commands remain for existing tools. Native/TypeScript tests not executed.

Composite keyboard routing now runs only in composite mode, preserving native shell ownership. Focus loss discards pending camera deltas and held input; wheel values are bounded before camera math. Main Scene uses its existing default shortcuts; preview keyboard profile is not yet unified with main Scene, and physical authored actions remain to migrate. These are source changes, not verified native behavior.

## Unified Scene / Preview keyboard profile (Stage 4d)

The existing local `studio-preview-input.json` canonical InputFlow profile remains the single saved source for all seven editor navigation keys. Main Scene snapshots the same validated profile on Studio startup, applies it transactionally to SceneCommon stable IDs (101–107, plus 108 for Shift+Focus), and retains RMB gating and fixed arrow/Home controls. Native macOS/Windows letter-key forwarding supports A–Z. Trusted `studio.sceneInput.get` returns the process-effective bindings, not the current disk settings; HTML5 uses them for capture and hints. Focus overrides overlapping unmodified tool shortcuts. Saving a profile requires restarting Studio for Scene and reopening Preview sessions; no queued input is reinterpreted. Existing SDKs need no change. Mouse/pad remapping and main Scene touch/pad remain outstanding. Native/TS tests not run.

## Shared navigation device profile (Stage 4e)

The existing version-1 InputFlow profile now also stores grouped compatible device rebindings, using PreviewControls stable IDs 5/6 (mouse look/pan), 401/402/405/406 (stick pairs), 407/408 (trigger pair), and 403/404/409 (pad up/down/focus). Primary mouse selection is intentionally fixed; right/middle can swap. Main Scene maps the mouse pair to its context and native shell physical masks; preview resolves all device bindings. Partial axis/button swaps, duplicate pad buttons and wrong control types fail atomically. Legacy keyboard-only saves preserve device settings, and existing profile files remain valid. Main Scene gamepad input is not yet wired; its shared profile is retained for that stage. Browser settings and hints pending. No new gameplay profile, no dependency change.

## Device profile settings (Stage 4f)

Studio Input → Studio camera navigation now exposes compatible right/middle mouse swap, stick/trigger pair swaps and three distinct gamepad buttons. Main Scene native/HTML5 uses the same mouse profile; explicit physical Shift+RMB context menu remains unchanged. Open preview replies return effective `devices` alongside `bindings`, and both UI paths display the actual configured controls. Pad settings apply to independent preview sessions only until the main Scene pad adapter is implemented. No live rebind of in-flight gestures. Native and browser acceptance pending.

Hospital now displays the same session-effective device bindings: https://github.com/chromealex/AIVERSE-SDK-Hospital/commit/ba335a65a0b23258955070aa9dea411e8da28320. Both consumers display mouse and gamepad hints without resolving actions locally. Native Scene gamepad/touch input and authored tool migration remain pending. Hardware and native acceptance not certified.

## Main Scene touch and gamepad context (Stage 4h)

The persistent SceneDevices context uses the existing InputFlowAdapter contact slots/pinch/centroid and the same gamepad actions and physical normalization as independent previews. Its lifetime is separate from the stateless keyboard/mouse snapshot resolver. Touch is navigation-only in the main Scene (single finger orbit or ortho pan; two fingers pan/pinch; globe orbits rather than panning its target). Touch cannot select or edit authored objects until the editor gesture migration. Pad movement/look/zoom/focus honors the existing shared profile; no gameplay polling or new native pad poll is introduced in this stage. Neutral acquisition, disconnect and project/focus cancellation are explicit. `studio.viewportInput(kind=cameraDevice)` receives physical contact or standard pad state only; it is composite-only and suppresses navigation during captured authored interactions. Browser adapter and native backend remain pending. Regression source authored; not executed.

## Composite Scene device adapter (Stage 4i)

HTML5 ViewportPlaceholder forwards up to two physical touch contacts with pointer capture and cancellation, and polls the first connected standard-layout browser pad only while the Scene owns document focus and no authored gesture is active. One outstanding pad sample; disconnect and controller replacement reset acquisition. Touch navigation never emits an authored edit or pick. InputFlow owns gesture/action resolution. Native WebView standard Gamepad API availability is not certified; native non-composite pad backend remains a separate integration. No runtime tests executed.

## Native Scene gamepad ownership (Stage 4j)

Non-composite macOS, Windows and GTK Scene now has an explicit native focus predicate. The Studio host polls the first connected native controller once per tick only when that Scene is focused, visible, has no authored capture and no Game host exists. A Game host conservatively retains backend polling ownership even when suspended. Composite Scene continues to use browser snapshots; the two paths never both poll native devices. Controller changes, focus/visibility loss and project retirement reset neutral acquisition. Native GamepadState converts through the same shared standard physical adapter. Native touch events and preview native-pad fallback remain outstanding. Hardware/compilation acceptance not executed.

## Authored Scene primary gesture (Stage 5a)

StudioSceneEditInput owns persistent primary press/update/release and edit admission through InputFlow, including selection modifiers and drag threshold. Existing host tool hit tests and transactional document operations remain unchanged. Brush, spline, world-process and transform capture start only on the resolved edit press; normal picking requires a resolved click. Explicit cancellation clears scratch state rather than committing a captured edit. Project/visibility retirement and capture loss cancel; FX dock cannot author the map. Composite physical scenePointer RPC is introduced, consumer migration pending. Native tests authored, not run.

## Composite authored pointer adapter (Stage 5b)

HTML5 Scene forwards physical down/move/up events and modifier snapshots through scenePointer. Native SceneEdit InputFlow resolves click/drag and captured tool transactions; the browser no longer issues physical pick, handle or road/area gesture commands. A serialized bounded 128-sample FIFO preserves press/release order; overflow or failed request cancels capture rather than dropping an edge. Hover is opportunistic. Explicit programmatic legacy pick/handle APIs remain compatible. macOS window focus loss cancels Scene pointer capture. Native and TypeScript tests not executed.

## Scene shortcut InputFlow (Stage 5c)

Native Scene keyboard shortcuts use the local SceneShortcuts action context: Q/W/E/R tools, V hold-to-snap, delete, duplicate, brush radius and Escape. Authored capture and configured Focus/Fly gate shortcuts; destructive repeats are suppressed when repeat metadata is supplied. Host retains cancellation priority and existing transaction methods. macOS forwards key up/down and repeat; Windows forwards repeat flag. GTK repeat detection and composite keyboard adapter remain next steps. Native tests authored, not run.

## Composite Scene keyboard actions (Stage 5d)

HTML5 forwards physical keyboard down/up/repeat and modifier/button snapshots via sceneKey in the same serialized queue as authored pointer events. Tool buttons remain explicit programmatic UI commands; physical shortcut selection is native only. Native toolbar events update UI state. Fly continuous ticks contain motion keys only and suppress one-shot actions; active authored capture blocks keyboard motion. GTK tracks held physical keycodes to identify repeats (platform synthetic release/repress behavior remains to verify). Escape clears unsent pointer motion and is resolved natively. Native/TypeScript/GPU acceptance pending.

## Shortcut ownership hardening (Stage 5e)

The global application duplicate handler explicitly yields to the focused Scene physical adapter, independent of listener ordering. Escape repeats cannot cascade into a second cancellation/disarm. Pivot snap clears on cancellation outside project-loading ownership. Existing global save/undo/redo and toolbar button commands remain programmatic UI operations. Native, TypeScript and GPU tests not executed.

## Native touch adapters (Stage 5f)

Windows WM_POINTER touch contacts and GTK GDK_TOUCH events now feed the same navigation-only Scene touch resolver as composite HTML5; synthetic touchscreen mouse promotion is blocked to prevent authored edits. Contact limits, cancellation, focus and existing authored capture guard are retained. AppKit magnification events are routed as a physical TrackpadMagnify InputFlow action (trackpad gesture, not a macOS touchscreen). Native device/hardware compilation and acceptance remain pending. No new gameplay mappings.

## Native gamepad fallback for independent previews (Stage 5g)

Focused Studio WebViews may request a native pad snapshot through the existing input sample using `nativePad:true` when no standard browser controller is available. The host checks real native sender/window focus (not JSON claims), owner and package scope; native state never leaves C++, only resolved camera/action results. A single native preview session owns acquisition at a time; changes of source, session or controller reset the pad. Native polling is shared/throttled with non-composite Scene and disabled while a Game host exists. Browser gamepad samples remain supported. No new package privileges or raw device enumeration. Native runtime acceptance pending; Hospital UI opt-in follows separately.

## Fallback source transfer and Hospital consumer (Stage 5h)

Native fallback source/controller transitions now reset acquisition at the exact sample in the batch; held pad values cannot move the camera on keyboard-only samples. Entire batch validation precedes native polling. Hospital uses the same optional fallback marker (development implementation https://github.com/chromealex/AIVERSE-SDK-Hospital/commit/1c3eb81128c4db894d5e6e3f18aca9f735c68f66), without changing package capabilities or engine compatibility pin. Added source-transfer regression source. All native, TypeScript, actual hardware and GPU acceptance remain unverified. Hospital JavaScript syntax checked.

## Scene input regression gate (Stage 5i)

The legacy source contract now checks physical Q/W/E/R mappings in Scene InputFlow, host action dispatch, serialized composite key/pointer edges, explicit global Duplicate deferral and native toolbar notification. The source contract is registered as `studio_scene_input_source_contract` (EDITOR;INPUT) in CTest, so the existing unified runner reaches it. These guards do not prove native runtime behavior. The editor-extension skill documents the single-owner contract. Native builds, CTest, hardware and GPU acceptance remain pending.

## Exclusive touch ownership (Stage 5j)

Touch begin/move/end use the composite Scene ordered edge queue; cancellation or overflow retires local touch IDs with native capture. The native Scene rejects competing physical camera samples and shortcut down edges while touch is active, except Escape cancellation; key-up may release an existing pivot. Entering touch retires pad acquisition and held navigation time. Neutral pad acquisition is forbidden during touch, so a held pad cannot resume motion/focus after the gesture. Wheel/keyboard/direct physical camera samples cannot move an authored capture. Programmatic camera commands remain unchanged. Runtime, native builds, TypeScript and device acceptance pending.

## Revision-fenced transform capture (Stage 5k)

Native gizmo capture and the legacy handle adapter share the same host scope (project/map/epoch/revision). Begin does not overwrite an active capture, update/release cancel on scope change, and release consumes the scope before committing. All displayed transform commits carry the renderer map revision and are rejected if stale, missing a revision, locked or hidden. The existing native single compound property edit remains the sole authored commit. Cancellation also retires a legacy handle capture; renderer failure resets physical capture and brush disarm cancels an active stroke through the same path. Regression source checks stale revision preservation of history and single-step Undo/Redo. Native acceptance pending.

## Capture lifecycle reconciliation (Stage 5l)

Physical non-brush capture now fences both document epoch and map revision; the active compound brush is exempt from its own revision increments, but external cancellation invalidates capture. Existing legacy transform scope is also checked. Reconciliation runs before physical pointer processing, after shell Session replies and after agent polling, so external map edits retire a gesture even without further motion. Confirmed map replacement cancels capture before dispatch. Actual transform tool changes cancel capture through the host; identical toolbar snapshots and identical renderer tool assignments are idempotent. Globe and forest live-mode transitions retire capture instead of only clearing mouse flags. Escape and shortcut exclusion also account for legacy handle capture. Explicit programmatic commands, history APIs and persisted schema are unchanged. Native, web and hardware acceptance pending.

## Focus and selection ownership (Stage 5m)

Physical composite Scene input is admitted only from a focused native sender, with a single WebView capture owner. A retired sender cannot cancel a newer owner's gesture. Game focus acquisition retires Scene capture and native preview pad acquisition; background preview input batches return the unchanged camera without focus/picking. Scene DOM focusout cancels even within the same WebView. Transform capture is fenced by selection identity and lock/visibility flags in addition to map revision; ordinary pointer gestures also cancel on selection changes, with the compound brush exception. Legacy handle capture excludes physical mouse, wheel, keyboard navigation, touch and pad. Native window focus is authoritative at the shell boundary; within one WebView the DOM still owns element focus and already dispatched input cannot be recalled. No gameplay input API or package privilege changes. Native/TypeScript/hardware acceptance pending.

## Capture generation (Stage 5n)

Composite Scene acquires a native-issued decimal-string generation from its focused WebView before sending physical input. Every sample carries a strictly increasing sequence; stale generation, replay, out-of-order sample and wrong sender are rejected before cancellation or actions. A fresh pointer/first touch renews its generation, while native cancellation retires it. Keyboard ticks, wheel, pad and touch share the serialized bounded FIFO. The web queue discards a superseded local epoch after asynchronous acquisition, never reacquires on update/release, and never retries a rejected gesture. A fresh intentional action can reacquire after rejection; one stale starting gesture may be discarded rather than replayed. Physical composite shell protocol now requires a generation; native OS input, explicit programmatic/legacy handle commands, independent Preview sessions, SDK and gameplay input remain unchanged. The native helper is independent of renderer and registered in CTest on all Studio platforms. Hardware/WebView acceptance pending.

Cancellation acknowledgement retires only its lease; a fresh gesture queued after cancellation remains eligible to acquire a new generation. Initial acquisition omits the optional previous-generation field rather than serializing undefined. Escape invalidates unsent pre-Escape work. The exact generation helper and regression source passed compile-time assertions on GCC 14.2 and Clang 17 in an isolated Linux environment (no linked/native Studio build).

## Idle recovery and diagnostics (Stage 5o)

Rejected composite input can request a new idle capture generation using a native recovery hint, only for the focused owning/idle WebView. Recovery is a compare-and-swap acquisition and never replays the rejected gesture; stale/new owner races fail closed. Local pointer IDs, DOM capture, held keys and pad acquisition are cleared, and a standard pad must return to neutral after recovery. The existing `studio.sceneInput.get` reply exposes optional process-lifetime decimal-string capture counters; the Studio camera navigation settings show them with manual refresh. Queue overflow counts cover generation-validated cancellation notifications only. Counters do not expose native handles, project paths or raw input. Runtime and platform acceptance pending.

Recovery invalidates the pressed-edge set (including non-navigation shortcuts), so repeats and late key-up events without a corresponding accepted local press do not act. Reset releases DOM capture even during blur and preserves a queued overflow marker across consecutive cancellation requests. Overflow before any lease exists cannot be counted by the native admission metrics. The isolated generation/recovery helper and test source passed hash identity and C++20 compile-time assertions with GCC 14.2 and Clang 17. Linked Studio and real browser tests remain pending.

## Deterministic asynchronous input queue (Stage 5p)

The composite Scene uses a single dependency-light `SceneInputQueue` transport adapter rather than React-owned lease and FIFO state. React supplies native RPC, device-reset, focus eligibility and result callbacks; native InputFlow still resolves actions. The queue retains cancellation across Escape supersession, fences stale responses by local epoch, never acquires on orphan update/release, and cancels a known generation after transport failure without replay. Ten deferred-bridge tests exercise order/renewal, blur during acquisition/recovery, cancellation acknowledgement, late rejection, owner conflict, bounded overflow and transport failures. Registered in npm test:scene and the unified CTest inventory as `studio_scene_input_queue`. Full WebView/device and native Studio acceptance remain pending.

## Physical input deadlines and device state (Stage 5q)

Only the five physical Scene RPC kinds time out after 1500 ms in the shared bridge. The pending reply entry is deleted on timeout, so late replies cannot settle a new call. The ordered queue's existing failure path best-effort cancels a known generation (also deadline-bound) and discards failed input, never replaying an action. A missing acquisition reply never permits guessing a token. Programmatic viewport and long-running RPC retain diagnostic-only behavior. Physical pressed-edge and neutral-pad acquisition state is extracted into `sceneInputDevices.ts`; invalid device values reset acquisition, and fresh pointer/touch capture requires a neutral pad again. Deferred bridge tests include a cancellation timeout and 256-gesture stress fixture. Full native and WebView acceptance pending; a transport deadline does not roll back an already executed native action or guarantee remote cancellation if delivery fails.

## Native capture watchdog (Stage 5r)

Composite Scene leases expire after 4000 ms without accepted input, using a host monotonic clock. The native UI tick and admission path check expiry before accepting a new sample. Expiry retires the generation and invokes the existing full capture rollback/reset path (no commit). Focused HTML5 Scene sends a lease-only heartbeat at 500 ms intervals when the FIFO is idle, including during stationary gestures; it never acquires a generation or sends a camera/action sample. Heartbeat has the same 1500 ms physical RPC deadline; rejection clears local capture without automatically reacquiring. A late or wrong-owner sample cannot extend a retired lease. Heartbeat and watchdog expiration counters appear in existing diagnostics. Intervals are initial policy, not hardware measurements. Native UI thread must run to execute cancellation; a completed action is not undone. Native OS/legacy and independent preview protocols unchanged; rebuild the matching Studio web/native bundle. Full platform acceptance pending.

## Strict Preview acceptance gate (Stage 5s)

Run `bash tools/studio/verify_mac.sh` from the exact integration checkout. The single Studio CTest run now has a strict 16-test Preview Sessions JUnit gate; missing, skipped, duplicate, failed or unreadable required results fail verification even when CTest itself exits zero. Unrelated optional skipped tests are unchanged. The Mac entrypoint checks the skill catalog and Node 22+ before building, and deletes any previous JUnit report before invoking CTest. The headless runner additionally compiles and executes the portable capture generation/watchdog contract. Neither headless nor the JUnit gate replaces live-device acceptance.

Manual acceptance on the matching native and web bundle (use a disposable project or copy):
- Hold a stationary gizmo drag, brush stroke, touch gesture and pivot for at least 8 seconds; verify no premature expiry while heartbeat advances.
- Interrupt transport with a gesture active; allow at least 4 seconds after the last admitted activity and resume the UI thread; verify a watchdog increment, rollback of uncommitted edits, and no new Undo entry. Restore transport and perform a fresh intentional gesture; no stale sample may replay.
- Transfer focus between Scene, Game and independent preview windows; verify old owner releases and held/repeating keys or non-neutral controller samples cannot move the new owner.
- Complete one valid authored gesture; verify single-step Undo/Redo. Check native touch/trackpad and real pad neutral reacquisition.
- Open independent Studio and Hospital previews, check package scope/owner isolation and surviving camera output when closing another preview. Verify actual Metal rendering/picking and readback.

Record the exact engine/SDK revision, platform, bundle, JUnit file and manual observations. Do not mark the feature ready or merge from this gate alone.

## Hosted Preview contract coverage (Stage 5t)

The existing Studio HTML5 workflow also runs on pushes to `feature/studio-preview-sessions`. Its macOS job builds and runs the 15 non-GPU Preview/InputFlow contracts and uploads a JUnit report. The explicit `--contracts-only` gate excludes only `studio_preview_gpu` and labels the result as CI contracts only; the Mac workstation verification still requires all 16 tests including actual GPU. Hosted CI does not replace the live hardware/Hospital matrix. The workflow checks the skill catalog after native contracts.

## Hosted workflow repair (Stage 5u)

Stage 5t's CTest selector was corrupted by replacement-string expansion, duplicating the Windows job inside the macOS shell block. Stage 5u restores the original Windows job unchanged and repairs the complete quoted 15-case selector. Dependency-light workflow source guards run in existing Python discovery to check job uniqueness, branch trigger and selector/gate coverage. The strict workstation GPU requirement is unchanged.

## Portable Preview contract execution (Stage 5v)

The existing `tools/studio/verify_headless.sh` now executes PreviewSessions/Delivery, Readback, WebOwners and CaptureGeneration/Watchdog as real C++20 Release executables, with assertions active under NDEBUG. Its optional `--preview-only` mode runs the same four contracts without Node, CMake, engine link or GPU dependencies. Set `CXX=clang++` or `CXX=g++` to choose a compiler executable. This mode is not full Studio or GPU acceptance.

## Focused InputFlow runner (Stage 5w)

Run `CXX=clang++ bash tools/studio/verify_headless.sh --inputflow-only` or use the same headless entrypoint without options. The four registered header-only CMake tests cover Scene shortcut, Scene edit, Scene navigation and independent Preview input. The focused runner compiles the existing C++ test sources at -O2 -DNDEBUG and propagates compilation/execution failures. Warnings are enabled but not promoted to errors for these existing InputFlow headers. No Node, engine link or GPU needed. Real compilation/execution still pending. GitHub reports the Studio HTML5 workflow is manually disabled; a repository maintainer must enable it before hosted acceptance can run.

## Per-viewport quality and idle refresh (Stage 5x)

Trusted React native previews have independent local Performance, Balanced (default), and Detail quality choices. Idle maximum side/area is 256/192², 512/384², or 1024/768² pixels respectively, halved in each dimension during motion. The renderer never receives a request larger than the measured CSS rectangle except the existing 2-pixel minimum. The raw measured extent is retained so Detail is not accidentally clamped by the previous 512-pixel default. The toolbar displays the last delivered native frame's actual pixel resolution. Live refresh off suppresses periodic idle submissions only; missing/invalidated frames, camera changes, resize and quality changes still request a frame after native retirement. Existing hover stability, retry backoff, native pending/owner checks and frame-scoped picking remain. The settings are local to the mounted React component and do not change package grants, renderer ABI, gameplay, saved project data or Hospital's separate HTML consumer. Quality caps are policy choices, not measured frame-rate guarantees.

## SDK consumer quality controls (Stage 5y)

Hospital SDK development branch `feature/native-preview-integration` at https://github.com/chromealex/AIVERSE-SDK-Hospital/commit/96985862045bdb837d1d800b680e1de1333d4df1 now has the same Performance/Balanced/Detail presentation caps and independently controlled idle refresh in both floor and detail panels. The SDK keeps settings across map changes within its mounted view, displays delivered frame dimensions, restores settled resolution after motion even with periodic refresh disabled, and only schedules unchanged refresh while visible and not hovered. The native API, owner/picking grants, packaged HTML hash and existing engine pin are unchanged. Actual Node policy tests passed 3/3 on the exact inline excerpt; markup assertions were static. Full WebView/GPU/package acceptance remains pending. This is a consumer development reference, not a compatibility pin.

## Client delivery telemetry (Stage 6a)

Each trusted React Preview session owns a fresh bounded telemetry collector. Expand Preview delivery statistics to see last and trailing five-second mean submit-to-poll-delivery latency; delivery and new-image rates (not GPU FPS); estimated decoded PNG payload bytes/s and total; accepted, delivered, unchanged, backpressured, retired, failed and RPC error counts; and the local one-frame pending flag. Accepted frames that retire without output are counted separately from failures. Identical-image responses count as deliveries with zero image bytes. Rates use a fixed trailing five-second window capped at 256 deliveries; UI snapshots are throttled to approximately one second, and terminal RPC errors publish immediately. Collector resets on reopening, changing map/project, hiding or Reload. Only accepted matching-ticket replies count as deliveries; no extra bridge calls, persistent data, package access, or global GPU queue introspection. Actual native timing and browser paint/decode time are not measured. Hospital's separate HTML consumer is unchanged in this stage.
