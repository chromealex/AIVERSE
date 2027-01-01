# Reusable headless softlock checks

Implementation 69de0dc706.

Compared SoftlockMap.cpp and SoftlockMap.h against game/headless_softlock.fdg.
The native check opens gates in a local grid. The standalone host had been
decrementing the live blockers. Copy movement arrays before modelling, retain
read-only surface geometry, and expose slot, unit, breakable walls, puzzle
callback, search limits, report and optional frames separately.

Both headless_softlock_test vault cases passed in fixed and float. The options
case checks a real door, repeat inspection, tick and checksum, invalid player
and unit, and out-of-range frame. The original case still checks PNG output
and puzzle verdicts. Native editor and CLI callers remain until switched.
Next run the standalone vault fixture after the build window opens.
