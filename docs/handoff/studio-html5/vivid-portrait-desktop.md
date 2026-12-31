# VIVID Appearance in desktop Studio

Tested b49f92a0eb on Mac. Built nemi_studio in the existing debug tree.
Ran npm run typecheck and npm run build in apps/studio-web. Refreshed
the web bundle and assets and compared the JavaScript with the Vite
output. Deprecation warnings for Apple audio and WebKit APIs, one
unused lambda capture and a Vite chunk size warning remain.

The inventory for editor_windows and editor_ui used only built-ins.
Installed plugin windows now participate as well. The dock test covers
addition, removal, duplicates, malformed IDs and the 512 entry limit.
This leaves the native bridge and permissions unchanged.

The linked test installs the unmodified signed Human Creator 0.2.0
package using the catalog digest and author trust file. An isolated
profile and disposable project contain the Iris head. A test observer
binds the model via Studio calls, interacts with the plugin controls
and reads applied values. MCP discovers and opens the window and selects
the saved profile. The first run timed out waiting for an edited GPU
frame. The test now scrolls Apply back into view before submitting.
Inspected two local 1280x800 window captures from view_screenshot.
The later frame showed a shorter lower face and stronger highlights.
No screenshots, archive or external portrait assets included here.

The first combined run passed the panel checks but studio_human_appearance_session
aborted at line 120 after 95.64 s while checking the assembled character
GUID. The assertion covers completion, error and GUID together, so its
cause is unconfirmed. The unchanged standalone rerun passed in 58.32 s.
The repeated clean run passed that case in 6.14 s and additionally applied the reset before loading, checking
revision advancement and GPU status at each step. See the exact command
and results in docs/evidence/vivid-living-face-desktop-check.json and its log.
The app at the 6.0.0 branch base still reports 5.2.1. The plugin declares
Studio >=4.1.0 <5.0.0. Its legacy plugin API ran in this checkout.
This check does not change the declared range or certify a release binary.

Python unittest discovery under tools/studio passed 84 of 86 tests.
test_windows_camera_uses_hosted_desktop_and_scaled_client_points and
test_windows_physical_scenarios expect older PowerShell strings.
Both the test and stage_windows_launch.ps1 match origin/6.0.0.
No Windows execution in this check.
