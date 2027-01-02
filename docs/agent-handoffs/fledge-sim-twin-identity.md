# Headless twin identity and diagnostics

Implementation 47b0340a89.

Compared with `engine/game/NativeLua.cpp`, `Native.cpp` and `NativeHotReload.cpp` at `1d8cb83910` on `codex/nemi-dec29-port`.

- The imported hooks now read the owning module ID from their state parameter, including aliases. It is separate from the script command definition ID. Assignments to the ID stay unsupported. Scalar and array writes still go through their existing owners.
- The replacement path reuses parsed hooks and their diagnostics per module and source, as in `NativeModules::luaTwinFor`. After 16 entries, retain the active hook before adding the next valid source. Rebind the existing state maps on activation. Saves still carry source and module state, with diagnostics outside the checksum and archive.
- As in `LuaTwin::report`, count every error, update the last message, and forward at most 64 distinct messages from each imported hook set. The shared script log can further coalesce repeated text.
- The existing importer supports a bounded Lua subset. Full Lua top-level code, unrestricted game APIs and mutable module IDs remain unsupported. The desktop library loader, file staging and folder scanning in `NativeHotReload.cpp` are outside this headless implementation. Neither C++ file is marked Ready.

Before the patch both initial `twin_identity_test.fdg` cases failed. Reading the ID returned Refused and a reactivated hook reported 1 error instead of 67. Filtered interpreter checks now pass 4/4 fixed and 4/4 float, including cache retention and the diagnostic cap. The existing `live twin` filter passed 6/6 fixed. Native builds and the full suite were not run.

Next implement the static-only `code:<id>` owner and verify its ordering against Lua edits during restore. Keep external code loading unavailable.
