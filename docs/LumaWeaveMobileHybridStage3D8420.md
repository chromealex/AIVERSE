# Stage 3D.8.4.20

Commit 944d265d87e933068c0ed19658edf62d5dbc4928 adds CPU signed surface bracket bisection and six-sample interval finite-difference normal estimation. Requires opposite certified endpoint signs and a continuous common field; uncertain midpoint stops refinement without discarding bracket. Normal error bounds sampled finite difference uncertainty, not analytic derivative or discretization error. GPU implementation, atlas sampling integration and lighting consumers pending. No builds/tests or main merge.
