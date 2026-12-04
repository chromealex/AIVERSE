# NEREID planetary swell

Build the AIVERSE web client first. Run `bash demos/planet-swell/web/build.sh WEB_BUILD OUTPUT` with its Emscripten CMake directory and a clean output directory. Serve OUTPUT over HTTP.

The AIVERSE platform loop drives Renderer3D and PlanetRenderer. A NEREID sphere sample places the buoy at the north pole of a 32 m ocean. The second reading evaluates the wave parameters supplied to the planet renderer at the same point. Neither reading requires GPU readback.

Pause and scrub through a six-second period or change the amplitude. With Playwright and Chrome installed, run `node demos/planet-swell/check.cjs URL CAPTURES` with an existing capture directory.
