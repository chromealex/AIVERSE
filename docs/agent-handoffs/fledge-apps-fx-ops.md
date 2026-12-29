# Fledge, apps: stage 69, effects of particles

- `apps/editor/fledge/fx_ops.fdg` holds seven operations: `fx_list`, `fx_get`, `fx_set`, `fx_delete`, `fx_templates`, `fx_import_unity`,
  `fx_bind`; `fx_templates.fdg` holds the 14 ready effects. `FxTemplates.cpp` is gone.
- `FxOps.cpp` is the host: it reads the files of effects, asks the engine for its warnings and checks, and runs the import of Unity.
- A step may carry `"kind":"fx"`: the change is noted as a change of effects.

Compared outside of the tree with the C++ from before on copies of three games: 12 800 random calls and 40 imports of prefabs of Unity give
the same answers, refusals, files and notes.

Times: `fx_list`, `fx_set`, `fx_templates` and the import take the same time as before within 10 %; `fx_get`, `fx_bind`, `fx_delete`
take 0.03 ms more than before (0.04 and 0.07, 0.12 and 0.15, 0.16 and 0.19 ms).

`tests/fledge/editor_ops.cpp` checks the steps of these operations; built by hand, it passes.

Not run: Windows, macOS, the effects editor of Studio by hand.
