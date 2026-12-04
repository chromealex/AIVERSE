# NEREID planetary swell

Build with sh demos/planet-swell/web/build.sh OUTPUT and serve OUTPUT over HTTP.
The section shows a 32 m sphere. The marker follows the fixed-point water sample
at the north pole. The mesh runs the shared planet shader and reads back the
centre vertex through WebGL 2 transform feedback. The period is six seconds.
Pause, scrub or change the amplitude. This is a water section, not a rigid-body solver.
