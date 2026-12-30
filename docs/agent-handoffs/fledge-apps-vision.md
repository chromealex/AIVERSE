# Vision diagnostics in standalone headless

Implementation 556be45395.

Compared the cache and dispatch against Vision.cpp and the reference selector
before d5df4972c4. The selector previously read a constant empty string.
Apply NEMI_VISION to new local, replay and desync runs, with the explicit
reference flag taking priority. It is not part of saves or wire data.
VisionLos.h delegates to FogSight. The standalone square uses the same
integer routines, including mode, clipping and negative radius.

Interpreter in fixed and float passed both viewer cases, two 12-tick
differential matches (flat with a blocker and planet with a boat), and
five headless project cases including replay without inherited options.
Both main and community entry points passed fledge check in both modes.
GPU dispatch remains native. Next run the compiled host with NEMI_VISION=check.
