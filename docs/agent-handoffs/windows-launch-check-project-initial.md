# The Windows Studio launch check uses a project that the stock Studio can start

Branch `fix/windows-launch-check-project`, base `main` at 4f8862a36c. Code commit c9527172bc.

## Problem

The Windows MSVC job of CI run 50210631616 passes all 1035 CTest cases and then fails in `windows_project_launch.ps1`
with "The packaged standalone player did not open a window." The check opens `demos/order-upgrade`. Its rules need the
native module `courtyard`, which the stock Studio does not contain. `studioGameLaunch` refuses the launch and the Game
panel shows "This Studio build lacks project native module: courtyard".

## Change

`stage_windows_launch.ps1` copies `demos/client-command-controls`: one map, no native module.

## Evidence

Windows MSVC Release, local, real GPU: `stage_windows_launch.ps1` without the software GL option fails before the
change with the same error as CI and passes after it. Full CTest on the base commit: 1043 pass, 3 skipped, 0 fail.

## Not run

The hosted Windows job, and the software GL and Vulkan acceptance steps that follow this check there. Run 50210631616
stopped before them. macOS, Linux, the Mac quick gate.

## Next step

Review; squash into main; watch the Windows MSVC job for the steps after this check.
