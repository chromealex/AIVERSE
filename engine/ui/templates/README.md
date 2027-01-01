# Screen templates (MCP `ui_screen_create`)

Each `<template>.rml` becomes `ui/screens/<name>.rml` of a game; `$NAME` is replaced by the screen name,
`$TITLE` by the title text (a `@key` or plain text). Templates bind the data model `meta` and the shared styles
`screens.rcss`. They have no scripts: `<body menu="...">` names the part of a screen, and `engine/ui/fledge/menus.fdg` and
`ready.fdg` fill `menu` in the model and do the actions of `call(...)`. Reference: docs/ui-scripting.md.

| Template | What |
|---|---|
| blank | header with back button, empty body; `ui.screen(name, {open = fn})` of a script hooks into it |
| home | main hub: currencies, Play, Shop / Profile / Settings / How to play |
| levels | map list from game.maps() with stars and locks from the profile; starts a match |
| shop | tabs: items for currencies, store products (real money), rewarded ads (ui/shop.json) |
| profile | avatar, editable name, level + XP bar, stats |
| settings | language, sound, music, how to play, reset progress |
| result | after a match (ui/screens.json "afterMatch"): victory / defeat, rewards |
| dialog | popup: title, text, OK / Cancel (`ok`, `cancel`: a Lua function or the name of an action; `alert`: OK only) |
