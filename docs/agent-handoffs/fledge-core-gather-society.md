# Contacts and disclosure in the gathering project

Implementation 994c52fe6f.

Base af720faefe. Compared setupCommunity in Community.h and the four
schema IDs, field widths and defaults in engine/world/SocietyEcs.h.
The existing society.advance remains the one knowledge owner. As in
Processes.cpp the caller commits person rows only after a successful step.

fledge check passed. The focused interpreter test passed with six directed
contacts, restricted disclosure, a stale generation, a repeated tick,
a rejected trust update and a successful registry restore. No native
project build in the quiet window. Next compare the community save and
tick log against the original factory after integration.
