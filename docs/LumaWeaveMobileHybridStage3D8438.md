# Stage 3D.8.4.38

Commit 24346711e1ba32baa7ac52789d3abcff9ca18029 adds shared GLSL/MSL signed interval validity, certified opposite-sign bracket, bisection decision and six-sample finite-difference normal with relative uncertainty rejection. Caller supplies conservative signed samples and arithmetic error; finite-difference uncertainty is not analytic derivative certification. Sampling across bricks, iterative refinement kernel and lighting integration pending. No builds/tests or main merge.
