# Command palette: Enter on an empty query never deletes (issue #236, 2026-11-30)

Owner Studio (MAIN integrator); branch fix/palette-destructive-236 from origin/main 35ac3a20e.

- Cause: `CommandPalette` preselected row 0 and Enter ran it; on an empty query every command tied and `searchCommands` sorted ties by title, so with a selection and no palette history Edit > Delete was row 0.
- `apps/studio-web/src/commandSearch.ts`: `CommandEntry.destructive`; on an empty query ties keep entry (menu) order, with text they still sort by title. `defaultActiveIndex(flat, query)` preselects the first enabled non-destructive row on an empty query (also for a bare `>` / `/` prefix), -1 if none; with text, row 0. `enterTarget(flat, active, query, picked)` refuses a destructive row on an empty query unless the user moved to it with the arrow keys.
- `CommandPalette.tsx` keeps the user's pick per query (arrow keys or pointer hover; hover alone does not arm a destructive row for Enter) and otherwise shows the safe default. Click still runs any row.
- `App.tsx`: Edit > Delete is `danger: true` (red, as Hierarchy > Delete already is); palette entries take `destructive` from the menu item's `danger`. Window entries are added sorted by title, so their empty-query order stays the Window menu order.
- Tests: new case in `apps/studio-web/tests/workspaces.test.mjs` (menu order ties, default row not destructive for `''`, `>`, `> `, Delete in recent history first but not run, all-destructive list preselects nothing, arrow pick and typed `dele` still run Delete, typed ties alphabetical). The case fails against the previous `searchCommands` with row-0 preselection.
- Run on Linux: `npm run typecheck`, `npm run test:web` (all pass), `npm run build`, `python3 -m unittest discover -s tools/studio -p 'test_*.py'` (OK). Not run: manual Studio check, Mac quick gate (cloud).
