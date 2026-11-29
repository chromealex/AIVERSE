# Studio menus survive UIA Invoke focus bounce (issue #240, 2026-11-30)

Owner Studio (MAIN integrator); branch fix/studio-menu-blur-240 from origin/main 81a0cefe9.

- Cause: UIA `Invoke` (Narrator, Windows) on the focused WebView2 delivers window `blur`, `focus`, then the synthetic `pointerdown` / `click`. `StudioContextMenu` closed on `blur`, so the item unmounted before its click.
- New `apps/studio-web/src/ui/focusLoss.ts`: `closeOnWindowFocusLoss(target, onLost)` starts a 100 ms grace period on `blur`; `focus` cancels it; when it expires the menu closes only if `document.hasFocus()` is false. `focusLossTimer()` is the same check for element-level popovers.
- `StudioContextMenu` (every Studio context, dock, title-bar and flyout menu) uses `closeOnWindowFocusLoss`. The Scene toolbar Debug overlays popover used `onBlur` with `relatedTarget` (null on window blur); a blur to another element still closes it at once, a blur with no target closes after the grace period unless focus is back inside the popover. Other `blur` listeners (viewport fly keys release, key capture cancel) are not menus and are unchanged.
- Tests: `apps/studio-web/tests/focusLoss.test.mjs` (in `test:shell`): blur, focus, click runs the item; late click after a returned focus runs; a real blur closes after the grace period and an unmounted item does not run; repeated blurs keep one timer; dispose; popover inside/outside check.
- Run on Linux: `npm install --no-package-lock`, `npm run typecheck`, `npm run test:web` (all pass), `npm run build`, `python3 -m unittest discover -s tools/studio -p 'test_*.py'` (55 OK). Not run: Windows Narrator / `windows_project_launch.ps1` (it still uses a real mouse click from PR #238), Mac quick gate (cloud).
- Next: on a Windows host, switch `Click-Control` in `apps/studio-native/tests/windows_project_launch.ps1` back to `Invoke-Control` for the dock menu item to cover this path.
