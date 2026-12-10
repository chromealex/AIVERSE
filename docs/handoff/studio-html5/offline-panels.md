# Studio offline panels

Plugin Manager discovers user-installed directories containing panel.json and panel.html in StudioPlugins. No project discovery, automatic execution or native module is permitted. A panel must be explicitly opened. Only unprivileged sandboxed web content is supported. Manifest schema aiverse-panel-1 requires id matching the directory, title, version, description and sha256 for the UTF-8 entry. Integrity does not prove authorship. Install only trusted packages.

## Verification · 39b41c2af845aeaa015983014e8ba1d2a7d8658b

Changes cover CMakeLists.txt, StudioPlugin.cpp, PluginManagerPanel.tsx, types.ts, tools/medical-sdk/manager.py, tests/studio_offline_panels.py, the roadmap and feature record. The manager lists external packages, rechecks the digest on open and runs each panel in a sandboxed iframe with no same-origin access.

PASS for empty directory, replacement, removal, corrupted neighbors, modified and oversized entries, traversal and symlinks. Existing plugin manager lifecycle, TypeScript and production web build passed. An obsolete build plan tried to copy a removed bundled entry. Regenerate CMake configuration before rebuilding. See the latest native acceptance note below.

The initial macOS smoke test opened a blank child document. The WebKit delegate now permits only inline srcdoc children beneath a trusted Studio document, with native commands restricted to the main frame. Native macOS build and launch passed using the development server and the production frontend. A separately extracted external panel opened from Plugin Manager in a fresh profile and rendered its own navigation and demo. File selection, download behavior and Windows have not had end-to-end native verification.
