# Construction web acceptance, 2026-12-03

Owner construction. Branch codex/construction-preview-dec03 at d39fc52e2612e0f8339c2740674e94061415a63a. Changed demos/construction-preview/rules.json. The initial browser run warned about townhall and rendered the fallback. Selected the built-in workshop shape. No format, API or footprint change.

The external native consumer compiled before and after export. 30 library tests passed. Rebuilt the 19.9 MB Web bundle. The embedded browser lacked WebGL 2 on both visits. Isolated Chrome with SwiftShader loaded 56 resources on each visit, accepted F6, H on cold load and K after reload, with no unknown-shape warning. Saw red placement over water and the workshop under construction on the selected dry cells. Not a physical GPU result. Next integrate media, bundle digests and rerun the Mac suite from the combined tree.
