# Engine header ownership migration

Implementation commit 0dffac440 moves 35 public headers. The complete old and new paths are in docs/features/engine-layer-ownership.json. Consumers now include the corresponding engine path. Existing namespaces, declarations and component types are preserved.

Local verification on macOS ran python3 tools/layers/check_layers.py (zero edges), python3 tools/libraries/catalog.py check (162 entries), python3 tools/skills/catalog.py check (309 skills), and python3 tools/skills/audit.py --strict (zero errors and warnings). Build and combined-tree CTest acceptance are pending.
