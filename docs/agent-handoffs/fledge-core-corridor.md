# Fledge, core: following a way on a navigation mesh

Deleted from `engine/nav`: `PathCorridor.h`, `Steering.h`, `GpuNavCorridor.h`, their test and the kernels `rays`, `cut_corners` and `steer`
(`corridor.fdg`). `NavMesh.h` lost the functions that only they used (`raycast`, `moveAlongSurface`, `surfaceY`, `rectBounds`,
`corridorPoints`, `reversePortal`), Fledge the exports `nemi_fdg_nav_pull*`.

Nothing in this repository used them outside of tests. The Fledge packages `navigation/corridor` and `navigation/crowd` do the same for code in Fledge;
they have no GPU kernels.
