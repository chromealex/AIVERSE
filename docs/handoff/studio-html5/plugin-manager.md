# Plugin Manager

Open Window → Plugin Manager in a desktop project. The on-demand panel docks on the right. Use Find Window to focus it after detaching. The panel calls studio.pluginManager on a background worker. Only fixed actions are accepted. No paths, shell arguments, archive code or URLs come from React or a project. The MCP operation studio_plugins_status reads local state only.

For a disposable test profile set AIVERSE_STUDIO_PLUGIN_HOME to an empty absolute directory. Run exerciseManager in apps/studio-web/tests/pluginManager.tsx in separate processes with phases install, update, remove and clean. For update, point AIVERSE_STUDIO_PLUGIN_CATALOG to a local catalog containing a higher test version, keep it in the remaining phases. Never run this test against a personal installation. Verify button wrapping at 260 px. Check removal cancellation and the pending restart notice.

The panel uses native installation state. The web-only preview explains desktop availability. See https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plugin.md for distribution and recovery.
