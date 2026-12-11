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
