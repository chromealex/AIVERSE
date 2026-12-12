# Plugin Manager

Open Window → Plugin Manager in a desktop project. It lists every plugin of the package catalog and installs, updates or removes any of them; plugin windows then open from Window → Plugins (see plugin-windows.md). The on-demand panel docks on the right. Use Find Window to focus it after detaching. The panel calls studio.pluginManager on a background worker. Only fixed actions are accepted. No paths, shell arguments, archive code or URLs come from React or a project. The MCP operation studio_plugins_status reads local state only.

For a disposable test profile set AIVERSE_STUDIO_PLUGIN_HOME to an empty absolute directory. Run exerciseManager in apps/studio-web/tests/pluginManager.tsx with a catalog plugin id (vision-sdk for an HTML window, medical-sdk for a native package) in separate processes with phases install, update, remove and clean. For update, point AIVERSE_STUDIO_PLUGIN_CATALOG to a local catalog containing a higher test version, keep it in the remaining phases. Never run this test against a personal installation. Verify button wrapping at 260 px. Check removal cancellation and the pending restart notice.

The panel uses native installation state. The web-only preview explains desktop availability. See https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plugin.md for distribution and recovery.

## Browse, plugin page and download progress

The panel has a search field (all words must match title, id, summary or description; title matches first), filter
tabs (All, Installed, Updates, Not installed, with counts) and a list. Clicking an item opens the plugin page beside the
list when the panel is wider than 620 px, or in place of it with a back button when narrower. The page shows the logo
for the current theme, badges, Website and Release notes links, the actions, a gallery of images and videos, the full
description, and cards for the version (installed, available, download size, platform, license) and dependencies
(requires with ready/disabled/missing state, required by; each is clickable), plus the plugin's windows.

Page data comes from the catalog entry: `description` (text or `{en, ru}`; blank-line paragraphs, `- ` lines form a
list), `media` (`[{type: image|video, url, poster?, caption?}]`, https only, at most 16) and `license`. The live
AIVERSE-PACKAGES index does not carry these yet, so `tools/studio-plugins/catalog.json` supplies them for the same id.

While install or update runs, the manager writes `<plugin home>/.downloads/progress.json` (phase, received, total)
at most every 0.15 s and removes it at the end. `studio.pluginProgress` reads it (ignored when older than 30 s) and the
panel polls it every 250 ms to draw a progress bar on the button's page and in the list.
