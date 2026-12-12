# Studio plugin extensions

Goal: plugins install into Studio and can change any registered part of it: add windows, menu items, commands
and slot content, and change or hide built-in items. Design (approved 2026-12-11):
one package format `aiverse-studio-plugin-1`, one contribution registry that built-in Studio UI and plugins share,
and two trust levels.

| Trust | Runs as | Can install from |
| --- | --- | --- |
| `sandboxed` | Opaque-origin iframe, RPC with permission checks | Catalog or local package |
| `trusted` | JS module in the Studio origin, optional native module | AIVERSE-PACKAGES catalog only, or Dev mode (explicit, with a warning) |

Stages, one PR each: P0 registry · P1 manifest v1, enable/disable state, permissions, generic native loader
(replaces the medical/hospital contracts in `StudioPlugin.cpp`) · P2 trusted runtime `activate(studio)` ·
P3 sandboxed RPC · P4 slots and wrap/replace/hide in built-in windows · P5 Dev mode, API types package, example,
skill, MCP · P6 signed catalog.

## Contribution registry (P0)

`apps/studio-web/src/contributions.ts`. Every contribution has an owner, `studio` or a plugin id, and a local id;
the registered id is `<owner>:<id>`. Each call returns a `Disposable`; `disposeOwner(owner)` removes everything an
owner added, so a plugin is disabled or reloaded without a restart.

- `contributeMenuItem(owner, menu, item)`: adds to a top menu (`file`, `edit`, `window`) or a submenu by path
  (`window/appearance`). `before`/`after` name a sibling id.
- `overrideMenuItem(owner, path, {label, hidden, disabled})`: changes a built-in or contributed item by its stable path
  (`edit/dup`, `window/appearance/dark`). `disabled` can only disable; Studio state still disables items.
  A hidden item also leaves the command palette.
- `contributeSlot(owner, slot, {id, order, render})` with `<ExtensionSlot slot props/>`
  (`components/ExtensionSlot.tsx`) at the place in a window. Each contribution renders inside its own error boundary.
- `App.tsx` applies the registry to the menu bar, so the palette sees contributed items as well.

P0 adds no slot to a built-in window yet (P4) and nothing calls the registry outside tests: Studio behaves as before.
Built-in menu item ids are the `id` fields in `App.tsx` and are part of the plugin API from now on; renaming one is a
breaking change.

Tests: `npm run test:dock` (includes `tests/contributions.test.mjs`).

## Package format, state and the native loader (P1)

### `aiverse-studio-plugin-1`

`<id>/plugin.json` in the release zip; every file it names is listed in `files` with its SHA-256 and is the only thing
extracted.

```json
{
  "abi": "aiverse-studio-plugin-1", "id": "outline-pro", "version": "1.0.0", "title": "Outline Pro",
  "studio": ">=4.0.0 <5.0.0",
  "trust": "trusted",
  "permissions": ["project.read", "ops:outline_pro_*"],
  "requires": {"outline": ">=1.0.0"},
  "entry": {"ui": "main.js", "style": "main.css", "native": {"darwin-arm64": "plugin.dylib"}},
  "contributes": {"windows": [{"id": "tools", "title": "Outline Tools", "titles": {"ru": "Инструменты"}}]},
  "files": {"main.js": "<sha256>", "main.css": "<sha256>", "plugin.dylib": "<sha256>"}
}
```

- `studio`: the Studio versions the plugin supports, as a semver range. The next Studio release is 4.0.0, so
  write `>=4.0.0 <5.0.0` (one major line). The manager checks only the range syntax today; the loader will
  refuse an out-of-range plugin from P2, so never publish an upper bound below `5.0.0` for 4.x.
- `trust`: `sandboxed` or `trusted`. A native module needs `trusted`. Trusted plugins install only from the
  AIVERSE-PACKAGES catalog (Dev mode comes in P5); Plugin Manager asks for confirmation before installing one.
- `permissions`: recorded at installation in `state.json`, shown in Plugin Manager. Enforced by the sandboxed runtime (P3).
- `requires`: `{id: range}`; ranges are `>=`, `>`, `<=`, `<`, `=` joined by spaces. Legacy
  `[{"id": ..., "baseline": "1.5.3"}]` means `>=1.5.3`.
- Catalog builds: `target` is `aiverse-studio-plugin-1` for a portable package or a host target (`darwin-arm64`) for one
  with a native module.
- Native module: export `aiverseStudioPluginV1` (the same request signature as before) and, with a native requirement,
  `aiverseBindV1`, which receives the first required plugin that has a module. Operation names must start with the
  plugin id with `-` replaced by `_` (`outline_pro_count`). An operation that already exists is not replaced.

### Enable / disable

Plugin Manager → Disable keeps the files and records the id in `<plugin home>/state.json`
(`{"schema":1,"disabled":[...],"permissions":{...}}`). Disabling is refused while an enabled plugin requires it;
enabling is refused while a requirement is missing or disabled. Disabled HTML windows disappear at once; native
plugins load and unload at the next start (`restart` in status). Removing a plugin drops its state entry. A damaged
state file reads as empty.

### Generic native loader

`apps/editor/core/StudioPlugin.cpp` loads every enabled package with `plugin.json` at start, in dependency order, and
knows no plugin id. The ABI selects the entry points:

| ABI | Module | Symbol | Windows | Ops |
| --- | --- | --- | --- | --- |
| `aiverse-studio-plugin-1` | `entry.native[target]` (optional) | `aiverseStudioPluginV1` | `contributes.windows` | Prefixed, need the open project |
| `aiverse-studio-1` (legacy) | `plugin.module` | `aiverseStudioV1` + `aiverseBindV1` | `main` | Need the open project |
| `aiverse-medical-1` (legacy) | `medical.module` | `aiverseMedicalV1` | none; extends Modeling and Simulation Profiler | Modeling tool group |

A plugin that fails to load (damaged file, missing or out-of-range requirement, invalid operation, sandboxed native
code, circular requirement) keeps its windows in the menu, disabled, with the reason; status reports it as `loadError`.
The two legacy ABIs stay for the 4.x line so the published Medical SDK 1.5.3 and Hospital SDK 0.2.0 packages keep working.

Tests: `python3 tests/studio_plugin_manager.py`; CTest `studio_plugin_loader` (`tests/studio_plugins/`, fake legacy and
current modules).
