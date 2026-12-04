# Dependent plugin host · H01

Tested source `06e9f2d860d2a21457d6f35f20f3dd8d78b77732` on feature/studio-plugin-dependencies. See [the delivery manifest](../features/studio-plugin-dependencies.json) for exact paths and [operation ownership](../handoff/studio-html5/dependent-packages.md).

The editor registry verifies the optional module and passes only its declared dependency. The Studio session supplies project context. The panel and manager expose prerequisites, restart state and removal checks. No hospital simulation resides in the host.

- The package manager test passed with temporary paths normalized by the recorded command. It covers download, offline install, checksums, rollback, crash recovery, update, downgrade refusal, removal and tag handling.
- Web typecheck and build succeeded. The full web suite reported 336 passing. The arm64 Studio and MCP builds succeeded. The first x86 host could not use an arm64 package.
- Hospital SDK tests/mcp.py checked empty, dependent only, dependency only and both installed with 506, 506, 508 and 509 registry entries. It exercised start, read and removal. Native Studio --dev with the installed panel exercised build, shift and replay after restart. Captures belong to the SDK.
- The owner review, merged-tree Mac quick gate, Windows coverage and publication remain pending. No main integration or release in this stage.
