# Planet route settings in replays

Implementation 591a948f14.

GameCore.cpp uses the first nonempty environment byte, with zero disabling
planet HPA. The native CLI sets that environment before opening any game.
The standalone host now passes it directly to the option parser so explicit
arguments win without modifying the parent process. Both replay paths
forward the resolved threshold, including the desync capture simulation.

All four headless_project tests passed in both fixed and float. One new
case checks the initial grid, restored grid and explicit argument priority.
Both standalone main and community entry points passed fledge check in
both modes. Next compare a planetary replay across the two executables.
