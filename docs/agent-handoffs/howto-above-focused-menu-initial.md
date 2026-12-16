# How to play opens above the main menu and the pause modal

Branch `fix/howto-above-menu`, base `main` at cec3f65ba5. Code commit d1281b50f6.

## Problem

"How to play" opened from the main menu or the pause modal appears under that menu. The press focuses the menu button,
and RmlUi (`Context::OnFocusChange`) pulls the focused document to the front when its z-index is automatic. Loading
`howto.rml` last does not help after that.

## Change

`howto.rml`: the body has `z-index: 1`, so it stays above documents with an automatic z-index. While the window is closed
the body still lets the pointer through.

## Evidence

`aiverse_ui_viewport_tests` loads the shipped `howto.rml` and `theme.rcss`, focuses a menu document under it and opens the
window. On Windows it fails without the fix (`How to play opens above the focused menu`) and passes with it. It also
checks that a closed window lets the pointer through.

## Not run

Linux, macOS, iOS, Android, web, the Mac quick gate. No new device check with this fix.

## Next step

Review; squash into main.
